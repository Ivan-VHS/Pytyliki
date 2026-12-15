#include "processor.h"
#include "workspace_layout.h"

#include <errno.h>
#include <inttypes.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORKBENCH_DEFAULT_REPEAT 3u
#define WORKBENCH_DEFAULT_WIDTH 1440u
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

static int print_profile_json(void)
{
    pl_processor_snapshot snapshot;
    if (pl_processor_scan(&snapshot) != 0) {
        fputs("processor profile scan failed\n", stderr);
        return 1;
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

static int print_shell_layout_json(uint32_t viewport_width)
{
    pl_workspace_layout layout;
    if (pl_workspace_layout_compute(viewport_width, &layout) != 0) {
        fprintf(stderr, "viewport width must be at least 520 pixels: %u\\n",
                (unsigned)viewport_width);
        return 2;
    }

    printf("{\\\"schema\\\":\\\"pytyliki.workspace-layout.v1\\\","
           "\\\"viewport_width\\\":%u,"
           "\\\"navigation\\\":{\\\"visible\\\":",
           (unsigned)viewport_width);
    print_bool(layout.navigation_visible);
    printf(",\\\"width\\\":%u},\\\"workspace\\\":{\\\"width\\\":%u},"
           "\\\"inspector\\\":{\\\"visible\\\":",
           (unsigned)layout.navigation_width,
           (unsigned)layout.workspace_width);
    print_bool(layout.inspector_visible);
    printf(",\\\"width\\\":%u}}\\n", (unsigned)layout.inspector_width);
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
        fputs("processor benchmark warm-up failed\n", stderr);
        return 1;
    }

    for (index = 0u; index < repeat; ++index) {
        if (pl_processor_benchmark_suite(WORKBENCH_ITERATIONS,
                                         WORKBENCH_MEMORY_MIB,
                                         WORKBENCH_MEMORY_PASSES,
                                         &results[index]) != 0) {
            fprintf(stderr, "processor benchmark run %u failed\n", index + 1u);
            return 1;
        }
        if (!results[index].integrity_ok) {
            fprintf(stderr, "processor benchmark run %u failed its integrity check\n", index + 1u);
            return 1;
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
         "  pytyliki --shell-layout --width 520..16384\n"
         "  pytyliki --help\n"
         "\n"
         "Shell layout reports panel geometry only. Processor profile is read-only.\n"
         "The suite runs bounded local CPU,\n"
         "memory and matrix workloads; it does not change firmware or devices.");
}

int main(int argc, char **argv)
{
    unsigned repeat = WORKBENCH_DEFAULT_REPEAT;
    int profile_requested = 0;
    int suite_requested = 0;
    int shell_layout_requested = 0;
    uint32_t viewport_width = WORKBENCH_DEFAULT_WIDTH;
    int json_requested = 0;
    int index;

    (void)setlocale(LC_NUMERIC, "C");

    for (index = 1; index < argc; ++index) {
        if (strcmp(argv[index], "--profile") == 0) {
            profile_requested = 1;
        } else if (strcmp(argv[index], "--suite") == 0) {
            suite_requested = 1;
        } else if (strcmp(argv[index], "--shell-layout") == 0) {
            shell_layout_requested = 1;
        } else if (strcmp(argv[index], "--width") == 0 && index + 1 < argc) {
            char *end = NULL;
            unsigned long parsed;
            errno = 0;
            parsed = strtoul(argv[++index], &end, 10);
            if (errno != 0 || end == argv[index] || *end != '\\0' ||
                parsed < 520u || parsed > 16384u) {
                fputs("--width must be an integer from 520 through 16384\\n", stderr);
                return 2;
            }
            viewport_width = (uint32_t)parsed;
        } else if (strcmp(argv[index], "--json") == 0) {
            json_requested = 1;
        } else if (strcmp(argv[index], "--repeat") == 0 && index + 1 < argc) {
            char *end = NULL;
            unsigned long parsed;
            errno = 0;
            parsed = strtoul(argv[++index], &end, 10);
            if (errno != 0 || end == argv[index] || *end != '\0' ||
                parsed < 1u || parsed > WORKBENCH_MAX_REPEAT) {
                fputs("--repeat must be an integer from 1 through 10\n", stderr);
                return 2;
            }
            repeat = (unsigned)parsed;
        } else if (strcmp(argv[index], "--help") == 0) {
            print_usage();
            return 0;
        } else {
            fprintf(stderr, "unknown or incomplete option: %s\n", argv[index]);
            print_usage();
            return 2;
        }
    }

    if (shell_layout_requested) {
        if (profile_requested || suite_requested || json_requested) {
            fputs("--shell-layout cannot be combined with profile, suite or --json\n", stderr);
            return 2;
        }
        return print_shell_layout_json(viewport_width);
    }

    if (profile_requested == suite_requested) {
        fputs("select exactly one of --profile or --suite\n", stderr);
        print_usage();
        return 2;
    }
    if (!json_requested) {
        fputs("the workbench CLI currently requires --json\n", stderr);
        return 2;
    }

    if (profile_requested) return print_profile_json();
    return run_suite(repeat);
}
