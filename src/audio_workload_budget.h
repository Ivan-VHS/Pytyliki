#ifndef PYTYLIKI_AUDIO_WORKLOAD_BUDGET_H
#define PYTYLIKI_AUDIO_WORKLOAD_BUDGET_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_AUDIO_WORKLOAD_SCHEMA_V1 1u
#define PYTYLIKI_AUDIO_WORKLOAD_MAX_WORKERS 64u
#define PYTYLIKI_AUDIO_WORKLOAD_MAX_BLOCK_FRAMES 8192u
#define PYTYLIKI_AUDIO_WORKLOAD_MAX_CHANNELS 8u

typedef enum pytyliki_audio_workload_status {
    PYTYLIKI_AUDIO_WORKLOAD_OK = 0,
    PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT = 1,
    PYTYLIKI_AUDIO_WORKLOAD_UNSUPPORTED_FORMAT = 2,
    PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET = 3,
    PYTYLIKI_AUDIO_WORKLOAD_OVERFLOW = 4
} pytyliki_audio_workload_status;

typedef struct pytyliki_audio_workload_request_v1 {
    uint32_t logical_threads;
    uint32_t physical_cores;
    uint32_t reserved_cores;
    uint32_t sample_rate_hz;
    uint32_t channels;
    uint32_t block_frames;
    uint32_t queue_blocks;
    uint64_t available_memory_bytes;
    uint64_t budget_memory_bytes;
    uint64_t per_worker_state_bytes;
} pytyliki_audio_workload_request_v1;

typedef struct pytyliki_audio_workload_plan_v1 {
    uint32_t schema_version;
    uint32_t worker_count;
    uint32_t reserved_cores;
    uint32_t sample_rate_hz;
    uint32_t channels;
    uint32_t block_frames;
    uint32_t queue_blocks;
    uint64_t bytes_per_audio_block;
    uint64_t bytes_per_worker;
    uint64_t total_planned_bytes;
    uint64_t memory_budget_bytes;
    uint64_t max_inflight_blocks;
    uint32_t hardware_access_performed;
    uint32_t audio_render_performed;
    uint32_t offline_worker_plan;
} pytyliki_audio_workload_plan_v1;

/*
 * Produces a deterministic offline-worker budget from caller-supplied,
 * read-only hardware and memory evidence. It does not probe hardware,
 * create threads, allocate audio buffers, render audio or touch a device.
 *
 * On failure, *out_plan is left unchanged.
 */
pytyliki_audio_workload_status
pytyliki_audio_workload_plan_create_v1(
    const pytyliki_audio_workload_request_v1 *request,
    pytyliki_audio_workload_plan_v1 *out_plan);

#ifdef __cplusplus
}
#endif

#endif
