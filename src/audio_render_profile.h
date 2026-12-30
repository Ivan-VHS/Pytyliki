#ifndef PYTYLIKI_AUDIO_RENDER_PROFILE_H
#define PYTYLIKI_AUDIO_RENDER_PROFILE_H

#include "processor.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_AUDIO_RENDER_PROFILE_ABI_VERSION UINT32_C(0x00010000)
#define PL_AUDIO_RENDER_PROFILE_MAX_WORKERS 256u

typedef enum {
    PL_AUDIO_WORKLOAD_PREVIEW = 0,
    PL_AUDIO_WORKLOAD_OFFLINE_VARIATIONS = 1
} pl_audio_workload;

typedef enum {
    PL_AUDIO_VECTOR_SCALAR = 0,
    PL_AUDIO_VECTOR_SSE2 = 1,
    PL_AUDIO_VECTOR_AVX = 2,
    PL_AUDIO_VECTOR_AVX2 = 3,
    PL_AUDIO_VECTOR_AVX512F = 4,
    PL_AUDIO_VECTOR_NEON = 5
} pl_audio_vector_hint;

typedef enum {
    PL_AUDIO_PROFILE_OK = 0,
    PL_AUDIO_PROFILE_INVALID_ARGUMENT = -1,
    PL_AUDIO_PROFILE_INVALID_REQUEST = -2,
    PL_AUDIO_PROFILE_INSUFFICIENT_MEMORY = -3
} pl_audio_profile_status;

typedef struct {
    uint32_t sample_rate;
    uint32_t channels;
    uint32_t block_frames;
    uint32_t maximum_workers;
    uint64_t scratch_budget_bytes;
    pl_audio_workload workload;
} pl_audio_render_request;

typedef struct {
    uint32_t abi_version;
    uint32_t sample_rate;
    uint32_t channels;
    uint32_t block_frames;
    uint32_t recommended_workers;
    uint32_t vector_width_f32;
    pl_audio_vector_hint vector_hint;
    uint64_t estimated_scratch_bytes;
    unsigned use_double_accumulation : 1;
    unsigned parallel_independent_variations : 1;
    unsigned deterministic_per_variation : 1;
    unsigned vector_dispatch_requires_host_verification : 1;
} pl_audio_render_profile;

/*
 * Selects a bounded render profile from measured CPU/OS capabilities and an
 * explicit memory budget. This is advice only: it does not start threads,
 * allocate scratch memory, execute SIMD instructions or touch audio devices.
 * The output is written only after the full request has passed validation.
 */
int pl_audio_render_profile_select(
    const pl_processor_snapshot *processor,
    const pl_processor_arm_capabilities *arm_capabilities,
    const pl_audio_render_request *request,
    pl_audio_render_profile *out);

#ifdef __cplusplus
}
#endif

#endif
