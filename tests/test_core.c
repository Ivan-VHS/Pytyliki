#include "core.h"
#include "pipeline.h"
#include "policy.h"
#include "processor.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL %s:%d: %s\\n", __FILE__, __LINE__, #condition); \
        return -1; \
    } \
} while (0)

static int test_cpu_profile_and_benchmark(void) {
    pl_cpu_info cpu;
    pl_benchmark benchmark;
    pl_suite_result suite;

    memset(&cpu, 0, sizeof(cpu));
    CHECK(pl_cpu_profile(&cpu) == 0);
    CHECK(cpu.logical_cpus >= 1u);
    CHECK(cpu.vendor[0] != '\\0');
    CHECK(cpu.model[0] != '\\0');

    memset(&benchmark, 0, sizeof(benchmark));
    CHECK(pl_run_benchmark(UINT64_C(10000), &benchmark) == 0);
    CHECK(benchmark.iterations == UINT64_C(10000));
    CHECK(benchmark.elapsed_ms >= 0.0);
    CHECK(pl_run_benchmark(0u, &benchmark) != 0);
    CHECK(pl_run_benchmark(UINT64_C(500000001), &benchmark) != 0);

    memset(&suite, 0, sizeof(suite));
    CHECK(pl_processor_benchmark_suite(UINT64_C(50000), 1u, 2u, &suite) == 0);
    CHECK(suite.integrity_ok != 0);
    CHECK(suite.checksum != 0u);
    CHECK(pl_processor_benchmark_suite(UINT64_C(50000), 0u, 2u, &suite) != 0);
    return 0;
}

static int test_processor_snapshot(void) {
    pl_processor_snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    CHECK(pl_processor_scan(&snapshot) == 0);
    CHECK(snapshot.architecture[0] != '\\0');
    /* Usable ISA flags require both hardware and OS-managed state. */
    CHECK(!snapshot.avx || (snapshot.avx_hw && snapshot.osxsave && snapshot.avx_os_state));
    CHECK(!snapshot.avx2 || snapshot.avx);
    CHECK(!snapshot.fma || snapshot.avx);
    CHECK(!snapshot.avx512f || (snapshot.avx && snapshot.avx512_os_state));
    CHECK(!snapshot.avx512_os_state || snapshot.avx_os_state);
    return 0;
}

static int test_read_only_source_analysis(void) {
    static const char *const source_path = "pytyliki-core-regression.c";
    static const char source_text[] =
        "void kernel(void) {\\n"
        "    __cpuid(regs, 1);\\n"
        "    __m256 vector;\\n"
        "    _mm_prefetch(ptr, 0);\\n"
        "    atomic_thread_fence(memory_order_relaxed);\\n"
        "}\\n";
    FILE *source = NULL;
    pl_analysis analysis;
    char details[2048];
    int result = -1;

#if defined(_MSC_VER)
    if (fopen_s(&source, source_path, "wb") != 0) source = NULL;
#else
    source = fopen(source_path, "wb");
#endif
    CHECK(source != NULL);
    CHECK(fwrite(source_text, 1u, sizeof(source_text) - 1u, source) ==
          sizeof(source_text) - 1u);
    CHECK(fclose(source) == 0);
    source = NULL;

    memset(&analysis, 0, sizeof(analysis));
    memset(details, 0, sizeof(details));
    result = pl_analyze_file(source_path, &analysis, details, sizeof(details));
    (void)remove(source_path);
    CHECK(result == 0);
    CHECK(analysis.files_scanned == 1u);
    CHECK(details[0] != '\\0');
    return 0;
}

static int test_deny_by_default_policy(void) {
    pl_role role;
    pl_action action;
    CHECK(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_READ));
    CHECK(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_ANALYZE));
    CHECK(!pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_BENCHMARK));
    CHECK(pl_policy_authorize(PL_ROLE_CONTRIBUTOR, PL_ACTION_PROPOSE_PATCH));
    CHECK(pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_APPLY_PATCH));
    CHECK(!pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_MANAGE_ACCESS));
    CHECK(pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_CHANGE_POLICY));
    CHECK(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_WRITE_FIRMWARE));
    CHECK(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_EXECUTE_INSPECTED_CODE));
    CHECK(pl_policy_parse_role("analyst", &role) == 0);
    CHECK(role == PL_ROLE_ANALYST);
    CHECK(pl_policy_parse_action("benchmark", &action) == 0);
    CHECK(action == PL_ACTION_BENCHMARK);
    CHECK(pl_policy_parse_role("root", &role) != 0);
    return 0;
}

static int test_reference_pipeline_contract(void) {
    pl_pipeline_plan plan;
    memset(&plan, 0, sizeof(plan));
    CHECK(pl_pipeline_build(PL_TARGET_C11, &plan) == 0);
    CHECK(plan.stage_count == PL_STAGE_COUNT);
    CHECK(plan.deterministic != 0);
    CHECK(plan.semantic_equivalence_required != 0);
    CHECK(plan.human_review_required != 0);
    CHECK(plan.is_reference_plan != 0);
    CHECK(plan.stages[0] == PL_STAGE_PARSE);
    CHECK(plan.stages[PL_STAGE_COUNT - 1u] == PL_STAGE_TEST);
    CHECK(pl_pipeline_build((pl_pipeline_target)99, &plan) != 0);
    CHECK(pl_pipeline_build(PL_TARGET_C23, &plan) == 0);
    return 0;
}

int main(void) {
    CHECK(test_cpu_profile_and_benchmark() == 0);
    CHECK(test_processor_snapshot() == 0);
    CHECK(test_read_only_source_analysis() == 0);
    CHECK(test_deny_by_default_policy() == 0);
    CHECK(test_reference_pipeline_contract() == 0);
    puts("Pytyliki native core tests passed");
    return 0;
}
