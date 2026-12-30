#include "audio_render_profile.h"

#include <limits.h>
#include <stddef.h>
#include <string.h>

#define PL_AUDIO_MIN_SAMPLE_RATE 8000u
#define PL_AUDIO_MAX_SAMPLE_RATE 192000u
#define PL_AUDIO_MAX_BLOCK_FRAMES 8192u
#define PL_AUDIO_BUFFERS_PER_WORKER 4u
#define PL_MIB_BYTES UINT64_C(1048576)

static uint32_t bounded_min_u32(uint32_t left, uint32_t right) {
    return left < right ? left : right;
}

static uint64_t bounded_min_u64(uint64_t left, uint64_t right) {
    return left < right ? left : right;
}

static pl_audio_vector_hint select_vector_hint(
    const pl_processor_snapshot *processor,
    const pl_processor_arm_capabilities *arm_capabilities,
    uint32_t *vector_width) {
    *vector_width = 1u;
    if (processor->avx512f != 0u) {
        *vector_width = 16u;
        return PL_AUDIO_VECTOR_AVX512F;
    }
    if (processor->avx2 != 0u) {
        *vector_width = 8u;
        return PL_AUDIO_VECTOR_AVX2;
    }
    if (processor->avx != 0u) {
        *vector_width = 8u;
        return PL_AUDIO_VECTOR_AVX;
    }
    if (processor->sse2 != 0u) {
        *vector_width = 4u;
        return PL_AUDIO_VECTOR_SSE2;
    }
    if (arm_capabilities != NULL &&
        arm_capabilities->neon_known != 0u &&
        arm_capabilities->neon != 0u) {
        *vector_width = 4u;
        return PL_AUDIO_VECTOR_NEON;
    }
    return PL_AUDIO_VECTOR_SCALAR;
}

int pl_audio_render_profile_select(
    const pl_processor_snapshot *processor,
    const pl_processor_arm_capabilities *arm_capabilities,
    const pl_audio_render_request *request,
    pl_audio_render_profile *out) {
    pl_audio_render_profile candidate;
    uint64_t bytes_per_worker;
    uint64_t effective_budget;
    uint64_t available_memory_bytes;
    uint32_t logical_cpus;
    uint32_t worker_limit;
    uint32_t vector_width = 1u;

    if (processor == NULL || request == NULL || out == NULL) {
        return PL_AUDIO_PROFILE_INVALID_ARGUMENT;
    }
    if (request->sample_rate < PL_AUDIO_MIN_SAMPLE_RATE ||
        request->sample_rate > PL_AUDIO_MAX_SAMPLE_RATE ||
        (request->channels != 1u && request->channels != 2u) ||
        request->block_frames == 0u ||
        request->block_frames > PL_AUDIO_MAX_BLOCK_FRAMES ||
        request->maximum_workers == 0u ||
        request->maximum_workers > PL_AUDIO_RENDER_PROFILE_MAX_WORKERS ||
        request->scratch_budget_bytes == 0u ||
        (request->workload != PL_AUDIO_WORKLOAD_PREVIEW &&
         request->workload != PL_AUDIO_WORKLOAD_OFFLINE_VARIATIONS)) {
        return PL_AUDIO_PROFILE_INVALID_REQUEST;
    }

    bytes_per_worker = (uint64_t)request->block_frames *
        (uint64_t)request->channels * (uint64_t)sizeof(float) *
        (uint64_t)PL_AUDIO_BUFFERS_PER_WORKER;
    effective_budget = request->scratch_budget_bytes;

    if (processor->available_memory_mib != 0u) {
        available_memory_bytes =
            processor->available_memory_mib > UINT64_MAX / PL_MIB_BYTES
                ? UINT64_MAX
                : processor->available_memory_mib * PL_MIB_BYTES;
        /* Keep at least fifteen sixteenths of reported free memory available
         * to the host, UI, OS and other audio services. */
        effective_budget = bounded_min_u64(
            effective_budget, available_memory_bytes / UINT64_C(16));
    }
    if (effective_budget < bytes_per_worker) {
        return PL_AUDIO_PROFILE_INSUFFICIENT_MEMORY;
    }

    memset(&candidate, 0, sizeof(candidate));
    candidate.abi_version = PL_AUDIO_RENDER_PROFILE_ABI_VERSION;
    candidate.sample_rate = request->sample_rate;
    candidate.channels = request->channels;
    candidate.block_frames = request->block_frames;
    candidate.vector_hint = select_vector_hint(
        processor, arm_capabilities, &vector_width);
    candidate.vector_width_f32 = vector_width;
    candidate.vector_dispatch_requires_host_verification = vector_width > 1u;
    candidate.deterministic_per_variation = 1u;

    logical_cpus = processor->base.logical_cpus;
    if (logical_cpus == 0u) logical_cpus = 1u;
    worker_limit = bounded_min_u32(logical_cpus, request->maximum_workers);

    if (request->workload == PL_AUDIO_WORKLOAD_PREVIEW) {
        candidate.recommended_workers = 1u;
    } else {
        const uint64_t memory_worker_limit = effective_budget / bytes_per_worker;
        if (memory_worker_limit == 0u) {
            return PL_AUDIO_PROFILE_INSUFFICIENT_MEMORY;
        }
        if (memory_worker_limit < (uint64_t)worker_limit) {
            worker_limit = (uint32_t)memory_worker_limit;
        }
        if (worker_limit == 0u) worker_limit = 1u;
        candidate.recommended_workers = worker_limit;
        candidate.parallel_independent_variations = worker_limit > 1u;
        candidate.use_double_accumulation = 1u;
    }

    candidate.estimated_scratch_bytes =
        bytes_per_worker * (uint64_t)candidate.recommended_workers;
    if (candidate.estimated_scratch_bytes > effective_budget) {
        return PL_AUDIO_PROFILE_INSUFFICIENT_MEMORY;
    }

    *out = candidate;
    return PL_AUDIO_PROFILE_OK;
}
