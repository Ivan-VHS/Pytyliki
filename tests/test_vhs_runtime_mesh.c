#define _POSIX_C_SOURCE 200809L
#include "vhs_runtime_mesh.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_mesh_rejects_invalid_batch_before_launch(void) {
    pl_vlf_registry_v1 registry;
    pl_vlf_execution_request_v1 requests[2];
    pl_vlf_execution_result_v1 results[2];
    pl_vlf_status status;

    pl_vlf_registry_init(&registry);
    memset(requests, 0, sizeof(requests));
    memset(results, 0, sizeof(results));

    requests[0].struct_size = (uint32_t)sizeof(requests[0]);
    requests[0].abi_version = PL_VLF_ABI_VERSION;
    requests[0].sandbox_directory = "/tmp/vlf-mesh-one";
    requests[0].require_network_denied = 1u;
    /* Consent is intentionally absent: preflight must reject the whole batch. */

    requests[1].struct_size = (uint32_t)sizeof(requests[1]);
    requests[1].abi_version = PL_VLF_ABI_VERSION;
    requests[1].sandbox_directory = "/tmp/vlf-mesh-two";
    requests[1].explicit_user_consent = 1u;
    requests[1].require_network_denied = 1u;

    status = pl_vlf_mesh_execute_parallel(
        &registry, requests, 2u, 2u, results);

    assert(status == PL_VLF_INVALID_ARGUMENT);
    assert(results[0].status == (uint32_t)PL_VLF_INVALID_ARGUMENT);
    assert(results[1].status == (uint32_t)PL_VLF_BATCH_NOT_STARTED);
    assert(strstr(results[1].diagnostic, "no child process was launched") != NULL);
}

static void test_mesh_enforces_batch_and_parallelism_limits(void) {
    pl_vlf_registry_v1 registry;
    pl_vlf_execution_request_v1 request;
    pl_vlf_execution_result_v1 result;

    pl_vlf_registry_init(&registry);
    memset(&request, 0, sizeof(request));
    memset(&result, 0, sizeof(result));

    assert(pl_vlf_mesh_execute_parallel(
        &registry, &request, 1u, 0u, &result) == PL_VLF_INVALID_ARGUMENT);
    assert(pl_vlf_mesh_execute_parallel(
        &registry, &request, 1u, PL_VLF_MESH_MAX_PARALLELISM + 1u,
        &result) == PL_VLF_LIMIT_EXCEEDED);
    assert(pl_vlf_mesh_execute_parallel(
        &registry, &request, PL_VLF_MESH_MAX_REQUESTS + 1u, 1u,
        &result) == PL_VLF_LIMIT_EXCEEDED);
}

int main(void) {
    test_mesh_rejects_invalid_batch_before_launch();
    test_mesh_enforces_batch_and_parallelism_limits();
    puts("VHS Runtime Mesh tests: 2 groups passed");
    return 0;
}
