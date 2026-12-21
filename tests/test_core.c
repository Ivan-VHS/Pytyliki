#include "core.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static void test_cpu_profile(void) {
    pl_cpu_info info;
    memset(&info, 0, sizeof(info));
    assert(pl_cpu_profile(&info) == 0);
    assert(info.logical_cpus >= 1u);
    assert(info.vendor[0] != '\0');
    assert(info.model[0] != '\0');
}

static void test_benchmark_bounds(void) {
    pl_benchmark benchmark;
    memset(&benchmark, 0, sizeof(benchmark));
    assert(pl_run_benchmark(UINT64_C(10000), &benchmark) == 0);
    assert(benchmark.iterations == UINT64_C(10000));
    assert(benchmark.elapsed_ms >= 0.0);
    assert(benchmark.score >= 0.0);
    assert(pl_run_benchmark(0u, &benchmark) != 0);
    assert(pl_run_benchmark(UINT64_C(500000001), &benchmark) != 0);
}

static void test_read_only_source_analysis(void) {
    const char *path = "pytyliki-core-contract-fixture.c";
    const char source[] =
        "#include <immintrin.h>\n"
        "static void inspect(void) {\n"
        "    __m256 value;\n"
        "    __cpuid(0, 0, 0, 0, 0);\n"
        "    (void)value;\n"
        "}\n";
    FILE *file = fopen(path, "wb");
    pl_analysis analysis = {0u, 0u, 0u};
    char details[2048];

    assert(file != NULL);
    assert(fwrite(source, 1u, sizeof(source) - 1u, file) == sizeof(source) - 1u);
    assert(fclose(file) == 0);

    assert(pl_analyze_file(path, &analysis, details, sizeof(details)) == 0);
    assert(analysis.files_scanned == 1u);
    assert(analysis.findings >= 2u);
    assert(analysis.read_errors == 0u);
    assert(strstr(details, "SIMD intrinsic") != NULL ||
           strstr(details, "CPUID feature discovery") != NULL);

    (void)remove(path);
}

int main(void) {
    test_cpu_profile();
    test_benchmark_bounds();
    test_read_only_source_analysis();
    return 0;
}
