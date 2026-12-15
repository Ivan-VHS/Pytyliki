#include "processor.h"

#include <errno.h>
#include <inttypes.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORKBENCH_DEFAULT_REPEAT 3u
#define WORKBENCH_MAX_REPEAT 10u
#define WORKBENCH_ITERATIONS UINT64_C(10000000)
#define WORKBENCH_MEMORY_MIB 8u
#define WORKBENCH_MEMORY_PASSES 2u

static void print_json_string(const char *value)
{
    const unsigned char *cursor = (const unsigned char *)(value != NULL ? value : "");
    putchar('"');
    while (*cursor != 0u) {
        const unsigned char ch = *cursor++;
        switch (ch) {
        case '"': fputs("\\\"", stdout); break;
        case '\\': fputs("\\\\", stdout); break;
        case '\b': fputs("\\b", stdout); break;
        case '\f': fputs("\\f", stdout); break;
        case '\n': fputs("\\n", stdout); break;
        case '\r': fputs("\\r", stdout); break;
        case '\t': fputs("\\t", stdout); break;
        default:
            if (ch < 0x20u) {
                printf("\\u%04x", (unsigned)ch);
            } else {
                putchar((int)ch);
            }
            break;
        }
    }
    putchar('"');
}

static void print_bool(unsigned value)
{
    fputs(value != 0u ? "true" : "false", stdout);
}

static int print_error_json(const char *code, const char *phase, const char *message)
{
    fputs("{\"schema\":\"pytyliki.report.v1\",\"ok\":false,\"error\":{\"code\":", stdout);
    print_json_string(code);
    fputs(",\"phase\":", stdout);
    print_json_string(phase);
    fputs(",\"message\":", stdout);
    print_json_string(message);
    fputs("}}\n", stdout);
    return ferror(stdout) ? 1 : 2;
}

static int print_profile_json(void)
{
    pl_processor_snapshot snapshot;
    if (pl_processor_scan(&snapshot) != 0) {
        return print_error_json("PYT-E0108", "profile", "processor profile scan failed");
    }

    fputs("{\"schema\":\"pytyliki.report.v1\",\"profile\":{\"architecture\":", stdout);
    print_json_string(snapshot.architecture);
    fputs(",\"cpu\":", stdout);
    print_json_string(snapshot.base.model);
    fputs(",\"vendor\":", stdout);
    print_json_string(snapshot.base.vendor);
    printf(",\"logical_processors\":%u,\"family\":%u,\"model_id\":%u"
           ",\"physical_memory_mib\":%" PRIu64 ",\"available_memory_mib\":%" PRIu64
           ",\"isa\":{\"sse2\":",
           snapshot.base.logical_cpus, snapshot.base.family, snapshot.base.model_id,
           snapshot.physical_memory_mib, snapshot.available_memory_mib);
    print_bool(snapshot.sse2);
    fputs(",\"sse4_2\":", stdout);
    print_bool(snapshot.sse42);
    fputs(",\"avx_hardware\":", stdout);
    print_bool(snapshot.avx_hw);
    fputs(",\"osxsave\":", stdout);
    print_bool(snapshot.osxsave);
    fputs(",\"avx_usable\":", stdout);
    print_bool(snapshot.avx);
    fputs(",\"avx2_usable\":", stdout);
    print_bool(snapshot.avx2);
    fputs(",\"avx512f_usable\":", stdout);
    print_bool(snapshot.avx512f);
    fputs(",\"aes\":", stdout);
    print_bool(snapshot.aes);
    fputs(",\"fma_usable\":", stdout);
    print_bool(snapshot.fma);
    fputs(",\"virtualization\":", stdout);
    print_bool(snapshot.virtualization);
    fputs("}}}\n", stdout);
    return ferror(stdout) ? 1 : 0;
}

static int run_suite(unsigned repeat)
{
    pl_suite_result results[WORKBENCH_MAX_REPEAT];
    pl_suite_result warmup;
    unsigned index;

    if (pl_processor_benchmark_suite(WORKBENCH_ITERATIONS,
                                     WORKBENCH_MEMORY_MIB,
                                     WORKBENCH_MEMORY_PASSES,
                                     &warmup) != 0) {
        return print_error_json("PYT-E0109", "benchmark", "processor benchmark warm-up failed");
    }

    for (index = 0u; index < repeat; ++index) {
        if (pl_processor_benchmark_suite(WORKBENCH_ITERATIONS,
                                         WORKBENCH_MEMORY_MIB,
                                         WORKBENCH_MEMORY_PASSES,
                                         &results[index]) != 0) {
            return print_error_json("PYT-E0109", "benchmark", "processor benchmark run failed");
        }
        if (!results[index].integrity_ok) {
            return print_error_json("PYT-E0109", "integrity", "processor benchmark run failed its integrity check");
        }
    }

    fputs("{\"schema\":\"pytyliki.report.v1\",\"suite\":{\"repeat\":", stdout);
    printf("%u,\"measured_runs\":%u,\"warmup_runs\":1,\"iterations\":%" PRIu64
           ",\"memory_mib\":%u,\"memory_passes\":%u,\"measurements\":[",
           repeat, repeat, WORKBENCH_ITERATIONS,
           WORKBENCH_MEMORY_MIB, WORKBENCH_MEMORY_PASSES);

    for (index = 0u; index < repeat; ++index) {
        const pl_suite_result *result = &results[index];
        if (index != 0u) putchar(',');
        printf("{\"run\":%u,\"integer_ms\":%.6f,\"memory_ms\":%.6f,"
               "\"matrix_ms\":%.6f,\"checksum\":\"%016" PRIx64
               "\",\"integrity_ok\":",
               index + 1u, result->integer_ms, result->memory_ms,
               result->matrix_ms, result->checksum);
        print_bool((unsigned)(result->integrity_ok != 0));
        putchar('}');
    }
    fputs("],\"integrity_ok\":true}}\n", stdout);
    return ferror(stdout) ? 1 : 0;
}

static void print_usage(void)
{
    puts("Pytyliki Workbench native diagnostic CLI\n"
         "Usage:\n"
         "  pytyliki --profile --json\n"
         "  pytyliki --suite --repeat 1..10 --json\n"
         "  pytyliki --help\n"
         "\n"
         "Processor profile is read-only. The suite runs bounded local CPU,\n"
         "memory and matrix workloads; it does not change firmware or devices.");
}

int main(int argc, char **argv)
{
    unsigned repeat = WORKBENCH_DEFAULT_REPEAT;
    int profile_requested = 0;
    int suite_requested = 0;
    int json_requested = 0;
    int index;

    (void)setlocale(LC_NUMERIC, "C");

    for (index = 1; index < argc; ++index) {
        if (strcmp(argv[index], "--profile") == 0) {
            profile_requested = 1;
        } else if (strcmp(argv[index], "--suite") == 0) {
            suite_requested = 1;
        } else if (strcmp(argv[index], "--json") == 0) {
            json_requested = 1;
        } else if (strcmp(argv[index], "--repeat") == 0 && index + 1 < argc) {
            char *end = NULL;
            unsigned long parsed;
            errno = 0;
            parsed = strtoul(argv[++index], &end, 10);
            if (errno != 0 || end == argv[index] || *end != '\0' ||
                parsed < 1u || parsed > WORKBENCH_MAX_REPEAT) {
                return print_error_json("PYT-E0107", "arguments", "--repeat must be an integer from 1 through 10");
            }
            repeat = (unsigned)parsed;
        } else if (strcmp(argv[index], "--help") == 0) {
            print_usage();
            return 0;
        } else {
            return print_error_json("PYT-E0107", "arguments", "unknown or incomplete command-line option");
        }
    }

    if (profile_requested == suite_requested) {
        return print_error_json("PYT-E0107", "arguments", "select exactly one of --profile or --suite");
    }
    if (!json_requested) {
        return print_error_json("PYT-E0107", "arguments", "the workbench CLI currently requires --json");
    }

    if (profile_requested) return print_profile_json();
    return run_suite(repeat);
}
