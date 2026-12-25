#include "audio_workload_budget.h"

#include <stddef.h>
#include <string.h>

#define PYTYLIKI_AUDIO_MIN_MEMORY_BYTES UINT64_C(1048576)

static int supported_sample_rate(uint32_t sample_rate_hz) {
    switch (sample_rate_hz) {
    case 44100u:
    case 48000u:
    case 88200u:
    case 96000u:
    case 176400u:
    case 192000u:
        return 1;
    default:
        return 0;
    }
}

static int checked_multiply_u64(uint64_t left, uint64_t right, uint64_t *out) {
    if (out == NULL || (right != 0u && left > UINT64_MAX / right)) {
        return 0;
    }
    *out = left * right;
    return 1;
}

static int checked_add_u64(uint64_t left, uint64_t right, uint64_t *out) {
    if (out == NULL || left > UINT64_MAX - right) {
        return 0;
    }
    *out = left + right;
    return 1;
}

pytyliki_audio_workload_status
pytyliki_audio_workload_plan_create_v1(
    const pytyliki_audio_workload_request_v1 *request,
    pytyliki_audio_workload_plan_v1 *out_plan) {
    pytyliki_audio_workload_plan_v1 candidate;
    uint64_t frame_samples;
    uint64_t bytes_per_block;
    uint64_t queued_audio_bytes;
    uint64_t bytes_per_worker;
    uint64_t memory_limited_workers;
    uint64_t planned_bytes;
    uint32_t core_limited_workers;
    uint32_t thread_limited_workers;
    uint32_t worker_count;

    if (request == NULL || out_plan == NULL) {
        return PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT;
    }

    if (request->logical_threads == 0u ||
        request->logical_threads > 1024u ||
        request->physical_cores == 0u ||
        request->physical_cores > 512u ||
        request->physical_cores > request->logical_threads ||
        request->reserved_cores >= request->physical_cores) {
        return PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT;
    }

    if (!supported_sample_rate(request->sample_rate_hz) ||
        request->channels == 0u ||
        request->channels > PYTYLIKI_AUDIO_WORKLOAD_MAX_CHANNELS ||
        request->block_frames < 64u ||
        request->block_frames > PYTYLIKI_AUDIO_WORKLOAD_MAX_BLOCK_FRAMES ||
        (request->block_frames % 16u) != 0u ||
        request->queue_blocks == 0u ||
        request->queue_blocks > 32u) {
        return PYTYLIKI_AUDIO_WORKLOAD_UNSUPPORTED_FORMAT;
    }

    if (request->available_memory_bytes < PYTYLIKI_AUDIO_MIN_MEMORY_BYTES ||
        request->budget_memory_bytes < PYTYLIKI_AUDIO_MIN_MEMORY_BYTES ||
        request->budget_memory_bytes > request->available_memory_bytes) {
        return PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET;
    }

    if (!checked_multiply_u64((uint64_t)request->channels,
                              (uint64_t)request->block_frames,
                              &frame_samples) ||
        !checked_multiply_u64(frame_samples, sizeof(float), &bytes_per_block) ||
        !checked_multiply_u64(bytes_per_block,
                              (uint64_t)request->queue_blocks,
                              &queued_audio_bytes) ||
        !checked_add_u64(queued_audio_bytes,
                         request->per_worker_state_bytes,
                         &bytes_per_worker)) {
        return PYTYLIKI_AUDIO_WORKLOAD_OVERFLOW;
    }

    if (bytes_per_worker == 0u) {
        return PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET;
    }

    core_limited_workers = request->physical_cores - request->reserved_cores;
    thread_limited_workers = request->logical_threads - request->reserved_cores;
    if (thread_limited_workers < core_limited_workers) {
        core_limited_workers = thread_limited_workers;
    }
    if (core_limited_workers > PYTYLIKI_AUDIO_WORKLOAD_MAX_WORKERS) {
        core_limited_workers = PYTYLIKI_AUDIO_WORKLOAD_MAX_WORKERS;
    }

    memory_limited_workers = request->budget_memory_bytes / bytes_per_worker;
    if (memory_limited_workers == 0u) {
        return PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET;
    }

    worker_count = core_limited_workers;
    if ((uint64_t)worker_count > memory_limited_workers) {
        worker_count = (uint32_t)memory_limited_workers;
    }
    if (worker_count == 0u ||
        !checked_multiply_u64((uint64_t)worker_count,
                              bytes_per_worker,
                              &planned_bytes)) {
        return PYTYLIKI_AUDIO_WORKLOAD_OVERFLOW;
    }

    memset(&candidate, 0, sizeof(candidate));
    candidate.schema_version = PYTYLIKI_AUDIO_WORKLOAD_SCHEMA_V1;
    candidate.worker_count = worker_count;
    candidate.reserved_cores = request->reserved_cores;
    candidate.sample_rate_hz = request->sample_rate_hz;
    candidate.channels = request->channels;
    candidate.block_frames = request->block_frames;
    candidate.queue_blocks = request->queue_blocks;
    candidate.bytes_per_audio_block = bytes_per_block;
    candidate.bytes_per_worker = bytes_per_worker;
    candidate.total_planned_bytes = planned_bytes;
    candidate.memory_budget_bytes = request->budget_memory_bytes;
    candidate.max_inflight_blocks =
        (uint64_t)worker_count * (uint64_t)request->queue_blocks;
    candidate.hardware_access_performed = 0u;
    candidate.audio_render_performed = 0u;
    candidate.offline_worker_plan = 1u;

    *out_plan = candidate;
    return PYTYLIKI_AUDIO_WORKLOAD_OK;
}
