#define _POSIX_C_SOURCE 200809L
#include "vhs_runtime_mesh.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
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


#if !defined(_WIN32)
#include <time.h>
#include <unistd.h>
#endif

static int test_verify_signature(const unsigned char *manifest,
                                 size_t manifest_size,
                                 const unsigned char *signature,
                                 size_t signature_size,
                                 const char *expected_digest,
                                 void *context) {
    (void)context;
    return manifest != NULL && manifest_size == 8u &&
           memcmp(manifest, "VLF-MAN1", 8u) == 0 &&
           signature != NULL && signature_size == 2u &&
           memcmp(signature, "ok", 2u) == 0 &&
           expected_digest != NULL &&
           strcmp(expected_digest,
                  "d8b92a12595e6175addc7ab7c904c22b75a2f5bc56c9a1022e787c18da394468") == 0;
}

#if !defined(_WIN32)
static uint64_t test_monotonic_ms(void) {
    struct timespec value;
    assert(clock_gettime(CLOCK_MONOTONIC, &value) == 0);
    return (uint64_t)value.tv_sec * UINT64_C(1000) +
           (uint64_t)value.tv_nsec / UINT64_C(1000000);
}

static void test_mesh_runs_two_sandboxed_jobs_concurrently(void) {
    static const unsigned char manifest[] = "VLF-MAN1";
    static const unsigned char signature[] = "ok";
    static const char *sleep_candidates[] = { "sleep" };
    static const char *sandbox_candidates[] = { "bwrap" };
    static const char *sleep_arguments[] = { "0.75" };
    pl_vlf_registry_v1 registry;
    pl_vlf_language_v1 language;
    pl_vlf_toolchain_v1 toolchain;
    pl_vlf_adapter_v1 adapter;
    pl_vlf_execution_request_v1 requests[2];
    pl_vlf_execution_result_v1 results[2];
    char sandbox_probe[PL_VLF_PATH_CAP];
    char sandbox_one[] = "/tmp/vlf-mesh-one-XXXXXX";
    char sandbox_two[] = "/tmp/vlf-mesh-two-XXXXXX";
    uint64_t started;
    uint64_t elapsed;
    pl_vlf_status status;

    if (pl_vlf_toolchain_discover(sandbox_candidates, 1u,
                                  sandbox_probe, sizeof(sandbox_probe)) != PL_VLF_OK) {
        puts("VHS Runtime Mesh overlap test skipped: bubblewrap is unavailable");
        return;
    }
    if (mkdtemp(sandbox_one) == NULL || mkdtemp(sandbox_two) == NULL) {
        if (sandbox_one[0] != '\0') (void)rmdir(sandbox_one);
        puts("VHS Runtime Mesh overlap test skipped: temporary workspace unavailable");
        return;
    }

    pl_vlf_registry_init(&registry);
    memset(&language, 0, sizeof(language));
    language.struct_size = (uint32_t)sizeof(language);
    language.abi_version = PL_VLF_ABI_VERSION;
    (void)snprintf(language.id, sizeof(language.id), "%s", "process-test");
    (void)snprintf(language.display_name, sizeof(language.display_name), "%s", "Process test fixture");
    language.extension_count = 1u;
    (void)snprintf(language.extensions[0], sizeof(language.extensions[0]), "%s", ".ptest");
    language.max_source_bytes = UINT64_C(1048576);
    assert(pl_vlf_language_register(&registry, &language) == PL_VLF_OK);

    memset(&toolchain, 0, sizeof(toolchain));
    toolchain.struct_size = (uint32_t)sizeof(toolchain);
    toolchain.abi_version = PL_VLF_ABI_VERSION;
    (void)snprintf(toolchain.id, sizeof(toolchain.id), "%s", "sleep.fixture");
    assert(pl_vlf_toolchain_discover(sleep_candidates, 1u,
                                     toolchain.absolute_path,
                                     sizeof(toolchain.absolute_path)) == PL_VLF_OK);
    (void)snprintf(toolchain.version, sizeof(toolchain.version), "%s", "host-fixture");
    assert(pl_vlf_toolchain_digest(toolchain.absolute_path,
                                   toolchain.executable_digest) == PL_VLF_OK);
    toolchain.available = 1u;
    assert(pl_vlf_toolchain_register(&registry, &toolchain) == PL_VLF_OK);

    memset(&adapter, 0, sizeof(adapter));
    adapter.struct_size = (uint32_t)sizeof(adapter);
    adapter.abi_version = PL_VLF_ABI_VERSION;
    (void)snprintf(adapter.id, sizeof(adapter.id), "%s", "process-test.sleep.v1");
    (void)snprintf(adapter.language_id, sizeof(adapter.language_id), "%s", "process-test");
    (void)snprintf(adapter.version, sizeof(adapter.version), "%s", "1.0.0");
    (void)snprintf(adapter.toolchain_id, sizeof(adapter.toolchain_id), "%s", "sleep.fixture");
    (void)snprintf(adapter.manifest_digest, sizeof(adapter.manifest_digest), "%s",
        "d8b92a12595e6175addc7ab7c904c22b75a2f5bc56c9a1022e787c18da394468");
    adapter.frontend_kind = PL_VLF_FRONTEND_INTERPRETER;
    adapter.state = PL_VLF_ADAPTER_PROFILED;
    adapter.required_capabilities = PL_VLF_CAP_PROCESS_SPAWN;
    adapter.max_source_bytes = UINT64_C(1048576);
    adapter.max_memory_bytes = UINT64_C(268435456);
    adapter.max_steps = UINT64_C(10000000);
    adapter.max_wall_time_ms = UINT64_C(10000);
    adapter.positive_cases = 1u;
    adapter.negative_cases = 1u;
    adapter.boundary_cases = 1u;
    adapter.conformance_passed = 1u;
    adapter.network_denied = 1u;
    assert(pl_vlf_adapter_install(&registry, &adapter, manifest, sizeof(manifest) - 1u,
                                  signature, sizeof(signature) - 1u,
                                  test_verify_signature, NULL) == PL_VLF_OK);

    memset(requests, 0, sizeof(requests));
    memset(results, 0, sizeof(results));
    requests[0].struct_size = (uint32_t)sizeof(requests[0]);
    requests[0].abi_version = PL_VLF_ABI_VERSION;
    requests[0].sandbox_directory = sandbox_one;
    requests[0].arguments = sleep_arguments;
    requests[0].argument_count = 1u;
    requests[0].granted_capabilities =
        PL_VLF_CAP_PROCESS_SPAWN | PL_VLF_CAP_CHILD_PROCESS_SPAWN;
    requests[0].memory_limit_bytes = UINT64_C(134217728);
    requests[0].step_budget = UINT64_C(1000000);
    requests[0].wall_time_limit_ms = UINT64_C(5000);
    requests[0].explicit_user_consent = 1u;
    requests[0].require_network_denied = 1u;
    (void)snprintf(requests[0].adapter_id, sizeof(requests[0].adapter_id), "%s",
                   adapter.id);

    requests[1] = requests[0];
    requests[1].sandbox_directory = sandbox_two;

    started = test_monotonic_ms();
    status = pl_vlf_mesh_execute_parallel(&registry, requests, 2u, 2u, results);
    elapsed = test_monotonic_ms() - started;

    (void)rmdir(sandbox_one);
    (void)rmdir(sandbox_two);

    assert(status == PL_VLF_OK);
    if (results[0].status == (uint32_t)PL_VLF_SANDBOX_UNAVAILABLE ||
        results[1].status == (uint32_t)PL_VLF_SANDBOX_UNAVAILABLE) {
        puts("VHS Runtime Mesh overlap test skipped: sandbox is unavailable in this runner");
        return;
    }
    assert(results[0].status == (uint32_t)PL_VLF_OK);
    assert(results[1].status == (uint32_t)PL_VLF_OK);
    assert(results[0].exit_code == 0u);
    assert(results[1].exit_code == 0u);
    assert(elapsed + UINT64_C(150) <
           results[0].elapsed_time_ms + results[1].elapsed_time_ms);
}
#endif

int main(void) {
    test_mesh_rejects_invalid_batch_before_launch();
    test_mesh_enforces_batch_and_parallelism_limits();
#if !defined(_WIN32)
    test_mesh_runs_two_sandboxed_jobs_concurrently();
#endif
    puts("VHS Runtime Mesh tests: 2 groups passed");
    return 0;
}
