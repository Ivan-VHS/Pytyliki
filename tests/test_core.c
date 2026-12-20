#include "core.h"
#include "pipeline.h"
#include "policy.h"
#include "processor.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static void test_cpu_profile(void) {
    pl_cpu_info info = {0};
    assert(pl_cpu_profile(&info) == 0);
    assert(info.logical_cpus >= 1u);
    assert(info.vendor[0] != '\0');
    assert(info.model[0] != '\0');
}

static void test_benchmark_bounds(void) {
    pl_benchmark result = {0};
    assert(pl_run_benchmark(UINT64_C(10000), &result) == 0);
    assert(result.iterations == UINT64_C(10000));
    assert(result.elapsed_ms >= 0.0);
    assert(pl_run_benchmark(0u, &result) != 0);
    assert(pl_run_benchmark(UINT64_C(500000001), &result) != 0);
}

static void test_processor_snapshot(void) {
    pl_processor_snapshot snapshot = {0};
    assert(pl_processor_scan(&snapshot) == 0);
    assert(snapshot.architecture[0] != '\0');
    assert(!snapshot.avx || (snapshot.avx_hw && snapshot.osxsave &&
                             snapshot.avx_os_state));
    assert(!snapshot.avx2 || snapshot.avx);
    assert(!snapshot.fma || snapshot.avx);
    assert(!snapshot.avx512f || (snapshot.avx && snapshot.avx512_os_state));
    assert(!snapshot.avx512_os_state || snapshot.avx_os_state);
}

static void test_processor_suite(void) {
    pl_suite_result suite = {0};
    assert(pl_processor_benchmark_suite(UINT64_C(50000), 1u, 2u, &suite) == 0);
    assert(suite.integrity_ok);
    assert(suite.checksum != 0u);
    assert(pl_processor_benchmark_suite(UINT64_C(50000), 0u, 2u, &suite) != 0);
}

static void test_reference_pipeline_and_policy(void) {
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

    assert(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_READ));
    assert(pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_ANALYZE));
    assert(!pl_policy_authorize(PL_ROLE_VIEWER, PL_ACTION_BENCHMARK));
    assert(pl_policy_authorize(PL_ROLE_CONTRIBUTOR, PL_ACTION_PROPOSE_PATCH));
    assert(pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_APPLY_PATCH));
    assert(!pl_policy_authorize(PL_ROLE_MAINTAINER, PL_ACTION_MANAGE_ACCESS));
    assert(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_CHANGE_POLICY));
    assert(!pl_policy_authorize(PL_ROLE_ADMIN, PL_ACTION_WRITE_FIRMWARE));
}

int main(void) {
    test_cpu_profile();
    test_benchmark_bounds();
    test_processor_snapshot();
    test_processor_suite();
    test_reference_pipeline_and_policy();
    puts("Pytyliki core tests passed");
    return 0;
}
