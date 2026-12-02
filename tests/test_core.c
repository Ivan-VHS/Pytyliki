#include "core.h"
#include "clinical_rules.h"
#include "pipeline.h"
#include "policy.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_cpu_and_benchmark(void) {
    pl_cpu_info cpu;
    pl_benchmark benchmark;
    assert(pl_cpu_profile(&cpu) == 0);
    assert(cpu.logical_cpus >= 1u);
    assert(cpu.vendor[0] != '\0');
    assert(cpu.model[0] != '\0');
    assert(pl_run_benchmark(UINT64_C(10000), &benchmark) == 0);
    assert(benchmark.iterations == UINT64_C(10000));
    assert(benchmark.elapsed_ms >= 0.0);
    assert(pl_run_benchmark(0, &benchmark) != 0);
    assert(pl_run_benchmark(UINT64_C(500000001), &benchmark) != 0);
}

    pl_processor_snapshot snapshot;
    assert(pl_processor_scan(&snapshot) == 0);
    assert(snapshot.architecture[0] != '\0');
    /* Usable AVX flags must include both CPU and OS-managed vector state. */
    assert(!snapshot.avx || (snapshot.avx_hw && snapshot.osxsave && snapshot.avx_os_state));
    assert(!snapshot.avx2 || snapshot.avx);
    assert(!snapshot.fma || snapshot.avx);
    assert(!snapshot.avx512f || (snapshot.avx && snapshot.avx512_os_state));
    assert(!snapshot.avx512_os_state || snapshot.avx_os_state);

    pl_benchmark b;
    assert(pl_run_benchmark(10000, &b) == 0);
    assert(b.iterations == 10000);
    assert(b.elapsed_ms >= 0);
    assert(pl_run_benchmark(0, &b) != 0);
    assert(pl_run_benchmark(UINT64_C(500000001), &b) != 0);

    pl_suite_result suite;
    assert(pl_processor_benchmark_suite(50000, 1, 2, &suite) == 0);
    assert(suite.integrity_ok);
    assert(suite.checksum != 0);
    assert(pl_processor_benchmark_suite(50000, 0, 2, &suite) != 0);

    const char *source_path = "pytyliki_test_input.c";
    FILE *source = fopen(source_path, "wb");
    assert(source);
    fputs("void kernel(void){\n __cpuid(regs, 1);\n __m256 v;\n _mm_prefetch(ptr, 0);\n atomic_thread_fence(memory_order_relaxed);\n}\n", source);
    fclose(source);

    pl_analysis analysis = {0};
    char details[1024];
    assert(pl_analyze_file(source_path, &analysis, details, sizeof(details)) == 0);
    assert(analysis.files_scanned == 1);
    assert(analysis.findings == 6);
    assert(strstr(details, "CPUID feature discovery") != NULL);
    assert(strstr(details, "cache prefetch hint") != NULL);
    remove(source_path);

static void test_policy(void) {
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
    assert(pl_policy_parse_action("benchmark", &action) == 0 && action == PL_ACTION_BENCHMARK);
    assert(pl_policy_parse_role("root", &role) != 0);
}

static void test_pipeline(void) {
    pl_pipeline_plan plan;
    assert(pl_pipeline_build(PL_TARGET_C11, &plan) == 0);
    assert(plan.stage_count == PL_STAGE_COUNT);
    assert(plan.deterministic);
    assert(plan.semantic_equivalence_required);
    assert(plan.human_review_required);
    assert(plan.is_reference_plan);
    assert(plan.stages[0] == PL_STAGE_PARSE);
    assert(plan.stages[PL_STAGE_COUNT - 1] == PL_STAGE_TEST);
    assert(pl_pipeline_build((pl_pipeline_target)99, &plan) != 0);
    assert(pl_pipeline_build(PL_TARGET_C23, &plan) == 0);
}

static void test_clinical_catalog(void) {
    size_t i;
    pl_clinical_rule rule;
    assert(pl_clinical_catalog_count() == 3u);
    for (i = 0; i < pl_clinical_catalog_count(); ++i) {
        assert(pl_clinical_catalog_get(i, &rule) == 0);
        assert(rule.requires_expert_signoff);
        assert(pl_clinical_rule_validate(&rule) != 0);
    }
    assert(pl_clinical_catalog_get(99u, &rule) != 0);
    assert(pl_clinical_catalog_get(0u, &rule) == 0);
    rule.approved_source = "approved-local-guideline:INF-CHAIN-001";
    assert(pl_clinical_rule_validate(&rule) == 0);
}

    remove(wav_path);
    pl_audio_free(&loaded);
    pl_audio_free(&audio);
    assert(pl_audio_generate_tone(&audio, 48000, 2, 24000.0, 1.0) != 0);

    puts("All processor, processor-DSP and core tests passed.");
    return 0;
}
