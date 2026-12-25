#include "audio_workload_budget.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdint.h>
#include <string.h>

static pytyliki_audio_workload_request_v1 valid_request(void) {
    pytyliki_audio_workload_request_v1 request;
    request.logical_threads = 32u;
    request.physical_cores = 16u;
    request.reserved_cores = 1u;
    request.sample_rate_hz = 48000u;
    request.channels = 2u;
    request.block_frames = 512u;
    request.queue_blocks = 8u;
    request.available_memory_bytes = UINT64_C(8589934592);
    request.budget_memory_bytes = UINT64_C(536870912);
    request.per_worker_state_bytes = UINT64_C(1048576);
    return request;
}

int main(void) {
    pytyliki_audio_workload_request_v1 request = valid_request();
    pytyliki_audio_workload_plan_v1 plan;
    pytyliki_audio_workload_plan_v1 preserved;

    memset(&plan, 0, sizeof(plan));
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_OK);
    assert(plan.schema_version == PYTYLIKI_AUDIO_WORKLOAD_SCHEMA_V1);
    assert(plan.worker_count == 15u);
    assert(plan.reserved_cores == 1u);
    assert(plan.bytes_per_audio_block == 4096u);
    assert(plan.bytes_per_worker == 1081344u);
    assert(plan.total_planned_bytes ==
           (uint64_t)plan.worker_count * plan.bytes_per_worker);
    assert(plan.total_planned_bytes <= plan.memory_budget_bytes);
    assert(plan.max_inflight_blocks == 120u);
    assert(plan.hardware_access_performed == 0u);
    assert(plan.audio_render_performed == 0u);
    assert(plan.offline_worker_plan == 1u);

    /* Memory pressure reduces workers without exceeding the requested budget. */
    request.budget_memory_bytes = UINT64_C(4) * UINT64_C(1081344);
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_OK);
    assert(plan.worker_count == 4u);

    /* Minimal viable host: leave one physical core available to the worker. */
    request.logical_threads = 1u;
    request.physical_cores = 1u;
    request.reserved_cores = 0u;
    request.channels = 1u;
    request.block_frames = 64u;
    request.queue_blocks = 1u;
    request.per_worker_state_bytes = 0u;
    request.available_memory_bytes = UINT64_C(1048576);
    request.budget_memory_bytes = UINT64_C(1048576);
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_OK);
    assert(plan.worker_count == 1u);
    assert(plan.bytes_per_audio_block == 256u);

    /* A failed call must never partially overwrite the caller's result. */
    memset(&preserved, 0x5a, sizeof(preserved));
    plan = preserved;
    request.channels = 9u;
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_UNSUPPORTED_FORMAT);
    assert(memcmp(&plan, &preserved, sizeof(plan)) == 0);

    request = valid_request();
    request.physical_cores = request.logical_threads + 1u;
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT);

    request = valid_request();
    request.block_frames = 513u;
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_UNSUPPORTED_FORMAT);

    request = valid_request();
    request.budget_memory_bytes = UINT64_C(1024);
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET);

    request = valid_request();
    request.available_memory_bytes = request.budget_memory_bytes - 1u;
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_MEMORY_BUDGET);

    request = valid_request();
    request.per_worker_state_bytes = UINT64_MAX;
    assert(pytyliki_audio_workload_plan_create_v1(&request, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_OVERFLOW);

    assert(pytyliki_audio_workload_plan_create_v1(NULL, &plan) ==
           PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT);
    assert(pytyliki_audio_workload_plan_create_v1(&request, NULL) ==
           PYTYLIKI_AUDIO_WORKLOAD_INVALID_ARGUMENT);
    return 0;
}
