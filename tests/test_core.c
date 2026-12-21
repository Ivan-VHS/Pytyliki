#include "core.h"
#include "pipeline.h"
#include "policy.h"
#include "processor.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return -1; \
    } \
} while (0)

static int test_cpu_profile_and_benchmark(void) {
    pl_cpu_info cpu;
    pl_benchmark benchmark;

    assert(pl_cpu_profile(&cpu) == 0);
    assert(cpu.logical_cpus >= 1u);
    assert(cpu.vendor[0] != '\0');
    assert(cpu.model[0] != '\0');

    assert(pl_run_benchmark(UINT64_C(10000), &benchmark) == 0);
    assert(benchmark.iterations == UINT64_C(10000));
    assert(benchmark.elapsed_ms >= 0.0);
    assert(pl_run_benchmark(0u, &benchmark) != 0);
    assert(pl_run_benchmark(UINT64_C(500000001), &benchmark) != 0);
}

static void test_processor_snapshot(void) {
    pl_processor_snapshot snapshot;

    assert(pl_processor_scan(&snapshot) == 0);
    assert(snapshot.architecture[0] != '\0');
    assert(!snapshot.avx ||
           (snapshot.avx_hw && snapshot.osxsave && snapshot.avx_os_state));
    assert(!snapshot.avx2 || snapshot.avx);
    assert(!snapshot.fma || snapshot.avx);
    assert(!snapshot.avx512f ||
           (snapshot.avx && snapshot.avx512_os_state));
    assert(!snapshot.avx512_os_state || snapshot.avx_os_state);
}

static void test_benchmark_suite(void) {
    pl_suite_result suite;

    assert(pl_processor_benchmark_suite(UINT64_C(50000), 1u, 2u, &suite) == 0);
    assert(suite.integrity_ok);
    assert(suite.checksum != 0u);
    assert(pl_processor_benchmark_suite(UINT64_C(50000), 0u, 2u, &suite) != 0);
}

static void test_source_analysis(void) {
    static const char *const path = "pytyliki_test_input.c";
    FILE *source = fopen(path, "wb");
    pl_analysis analysis = {0};
    char details[2048] = {0};

    assert(source != NULL);
    assert(fputs("void kernel(void) {\n"
                 "  __cpuid(regs, 1);\n"
                 "  __m256 value;\n"
                 "  _mm_prefetch(ptr, 0);\n"
                 "  atomic_thread_fence(memory_order_relaxed);\n"
                 "}\n", source) >= 0);
    assert(fclose(source) == 0);

    assert(pl_analyze_file(path, &analysis, details, sizeof(details)) == 0);
    assert(analysis.files_scanned == 1u);
    assert(analysis.read_errors == 0u);
    assert(analysis.findings == 6u);
    assert(strstr(details, "CPUID feature discovery") != NULL);
    assert(strstr(details, "cache prefetch hint") != NULL);
    assert(remove(path) == 0);
}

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
    CHECK(snapshot.architecture[0] != '\0');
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
        "void kernel(void) {\n"
        "    __cpuid(regs, 1);\n"
        "    __m256 vector;\n"
        "    _mm_prefetch(ptr, 0);\n"
        "    atomic_thread_fence(memory_order_relaxed);\n"
        "}\n";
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
    CHECK(details[0] != '\0');
    return 0;
}

static int test_deny_by_default_policy(void) {
    pl_role role;
    pl_action action;

    assert(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_READ));
    assert(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_ANALYZE));
    assert(!pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_BENCHMARK));
    assert(pl_policy_authorize(PL_ROLE_CONTRIBUTOR, PL_ACTION_PROPOSE_PATCH));
    assert(pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_APPLY_PATCH));
    assert(!pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_MANAGE_ACCESS));
    assert(pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_CHANGE_POLICY));
    assert(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_WRITE_FIRMWARE));
    assert(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_EXECUTE_INSPECTED_CODE));
    assert(pl_policy_parse_role("analyst", &role) == 0 && role == PL_ROLE_ANALYST);
    assert(pl_policy_parse_action("benchmark", &action) == 0 &&
           action == PL_ACTION_BENCHMARK);
    assert(pl_policy_parse_role("root", &role) != 0);
}

static int test_reference_pipeline_contract(void) {
    pl_pipeline_plan plan;

    assert(pl_pipeline_build(PL_TARGET_C11, &plan) == 0);
    assert(plan.stage_count == PL_STAGE_COUNT);
    assert(plan.deterministic);
    assert(plan.semantic_equivalence_required);
    assert(plan.human_review_required);
    assert(plan.is_reference_plan);
    assert(plan.stages[0] == PL_STAGE_PARSE);
    assert(plan.stages[PL_STAGE_COUNT - 1u] == PL_STAGE_TEST);
    assert(pl_pipeline_build((pl_pipeline_target)99, &plan) != 0);
    assert(pl_pipeline_build(PL_TARGET_C23, &plan) == 0);
}

int main(void) {
    test_cpu_and_benchmark();
    test_processor_snapshot();
    test_benchmark_suite();
    test_source_analysis();
    test_policy();
    test_pipeline();
    puts("All processor and core contract tests passed.");
    return 0;
}
