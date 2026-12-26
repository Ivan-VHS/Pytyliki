#ifndef PYTYLIKI_VHS_RUNTIME_MESH_H
#define PYTYLIKI_VHS_RUNTIME_MESH_H

#include "vhs_language_host.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_VLF_MESH_MAX_REQUESTS 64u
#define PL_VLF_MESH_MAX_PARALLELISM 16u

/*
 * Execute a preflighted batch of independent language-host requests.
 *
 * Every request is admitted before the first process is launched. Each request
 * must use a distinct sandbox_directory. max_parallel bounds the number of
 * child executions in flight; results remain in input order.
 *
 * PL_VLF_OK means the batch was dispatched and joined. Inspect each result's
 * status for the outcome of its process. If thread creation fails, outstanding
 * jobs are completed serially and PL_VLF_PROCESS_FAILED reports degraded
 * parallelism. A rejected preflight launches no process.
 *
 * The caller must keep registry, requests, their argv strings, and results
 * alive and immutable (except for result writes) until this call returns.
 */
pl_vlf_status pl_vlf_mesh_execute_parallel(
    const pl_vlf_registry_v1 *registry,
    const pl_vlf_execution_request_v1 *requests,
    size_t request_count,
    uint32_t max_parallel,
    pl_vlf_execution_result_v1 *results
);

#ifdef __cplusplus
}
#endif

#endif
