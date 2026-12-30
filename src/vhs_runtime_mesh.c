#include "vhs_runtime_mesh.h"

#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <process.h>
#else
#include <pthread.h>
#endif

typedef struct {
    const pl_vlf_registry_v1 *registry;
    const pl_vlf_execution_request_v1 *request;
    pl_vlf_execution_result_v1 *result;
} pl_vlf_mesh_worker_context;

static void set_result(pl_vlf_execution_result_v1 *result,
                       pl_vlf_status status,
                       const char *diagnostic) {
    if (result == NULL) return;
    memset(result, 0, sizeof(*result));
    result->struct_size = (uint32_t)sizeof(*result);
    result->abi_version = PL_VLF_ABI_VERSION;
    result->status = (uint32_t)status;
    if (diagnostic != NULL) {
        (void)snprintf(result->diagnostic, sizeof(result->diagnostic), "%s", diagnostic);
    }
}

static void execute_worker(pl_vlf_mesh_worker_context *context) {
    if (context == NULL || context->registry == NULL ||
        context->request == NULL || context->result == NULL) {
        return;
    }
    (void)pl_vlf_execute(context->registry, context->request, context->result);
}

#if defined(_WIN32)
static unsigned __stdcall execute_worker_entry(void *argument) {
    execute_worker((pl_vlf_mesh_worker_context *)argument);
    return 0u;
}
#else
static void *execute_worker_entry(void *argument) {
    execute_worker((pl_vlf_mesh_worker_context *)argument);
    return NULL;
}
#endif

static int same_sandbox_path(const char *left, const char *right) {
    if (left == NULL || right == NULL) return 0;
#if defined(_WIN32)
    return _stricmp(left, right) == 0;
#else
    return strcmp(left, right) == 0;
#endif
}

static pl_vlf_status preflight_batch(
    const pl_vlf_registry_v1 *registry,
    const pl_vlf_execution_request_v1 *requests,
    size_t request_count,
    pl_vlf_execution_result_v1 *results) {
    size_t index;

    for (index = 0u; index < request_count; ++index) {
        pl_vlf_adapter_v1 adapter;
        pl_vlf_toolchain_v1 toolchain;
        pl_vlf_status status = pl_vlf_execution_admit(
            registry, &requests[index], &adapter, &toolchain);

        if (status != PL_VLF_OK) {
            set_result(&results[index], status,
                       "request rejected during batch preflight");
            return status;
        }

        {
            size_t previous;
            for (previous = 0u; previous < index; ++previous) {
                if (same_sandbox_path(requests[index].sandbox_directory,
                                      requests[previous].sandbox_directory)) {
                    set_result(&results[index], PL_VLF_INVALID_ARGUMENT,
                               "each parallel request needs a distinct sandbox directory");
                    return PL_VLF_INVALID_ARGUMENT;
                }
            }
        }
    }
    return PL_VLF_OK;
}

pl_vlf_status pl_vlf_mesh_execute_parallel(
    const pl_vlf_registry_v1 *registry,
    const pl_vlf_execution_request_v1 *requests,
    size_t request_count,
    uint32_t max_parallel,
    pl_vlf_execution_result_v1 *results) {
    size_t index;
    pl_vlf_status status;

    if (registry == NULL || requests == NULL || results == NULL ||
        request_count == 0u || max_parallel == 0u) {
        return PL_VLF_INVALID_ARGUMENT;
    }
    if (request_count > PL_VLF_MESH_MAX_REQUESTS ||
        max_parallel > PL_VLF_MESH_MAX_PARALLELISM) {
        return PL_VLF_LIMIT_EXCEEDED;
    }

    for (index = 0u; index < request_count; ++index) {
        set_result(&results[index], PL_VLF_BATCH_NOT_STARTED,
                   "batch preflight has not completed");
    }

    status = preflight_batch(registry, requests, request_count, results);
    if (status != PL_VLF_OK) {
        for (index = 0u; index < request_count; ++index) {
            if (results[index].status == (uint32_t)PL_VLF_BATCH_NOT_STARTED) {
                set_result(&results[index], PL_VLF_BATCH_NOT_STARTED,
                           "batch rejected; no child process was launched");
            }
        }
        return status;
    }

    if (max_parallel == 1u || request_count == 1u) {
        for (index = 0u; index < request_count; ++index) {
            (void)pl_vlf_execute(registry, &requests[index], &results[index]);
        }
        return PL_VLF_OK;
    }

    index = 0u;
    while (index < request_count) {
        pl_vlf_mesh_worker_context contexts[PL_VLF_MESH_MAX_PARALLELISM];
#if defined(_WIN32)
        HANDLE workers[PL_VLF_MESH_MAX_PARALLELISM];
#else
        pthread_t workers[PL_VLF_MESH_MAX_PARALLELISM];
#endif
        const size_t remaining = request_count - index;
        const size_t wave_count = remaining < (size_t)max_parallel
            ? remaining : (size_t)max_parallel;
        size_t started = 0u;
        size_t joined;
        int scheduler_degraded = 0;

        memset(contexts, 0, sizeof(contexts));
        while (started < wave_count) {
            contexts[started].registry = registry;
            contexts[started].request = &requests[index + started];
            contexts[started].result = &results[index + started];

#if defined(_WIN32)
            {
                uintptr_t handle = _beginthreadex(
                    NULL, 0u, execute_worker_entry, &contexts[started], 0u, NULL);
                if (handle == 0u) {
                    scheduler_degraded = 1;
                    break;
                }
                workers[started] = (HANDLE)handle;
            }
#else
            if (pthread_create(&workers[started], NULL, execute_worker_entry,
                               &contexts[started]) != 0) {
                scheduler_degraded = 1;
                break;
            }
#endif
            ++started;
        }

        /* Join only after the whole wave has been launched. */
        for (joined = 0u; joined < started; ++joined) {
#if defined(_WIN32)
            DWORD wait_status = WaitForSingleObject(workers[joined], INFINITE);
            if (wait_status != WAIT_OBJECT_0) {
                wait_status = WaitForSingleObject(workers[joined], INFINITE);
                if (wait_status != WAIT_OBJECT_0) scheduler_degraded = 1;
            }
            CloseHandle(workers[joined]);
#else
            if (pthread_join(workers[joined], NULL) != 0) {
                scheduler_degraded = 1;
            }
#endif
        }

        if (scheduler_degraded) {
            size_t pending = index + started;
            while (pending < request_count) {
                (void)pl_vlf_execute(registry, &requests[pending], &results[pending]);
                ++pending;
            }
            return PL_VLF_PROCESS_FAILED;
        }

        index += wave_count;
    }

    return PL_VLF_OK;
}
