#include "processor.h"
#include "processor_affinity.h"
#include "processor_control.h"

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
            if (ch < 0x20u) printf("\\u%04x", (unsigned)ch);
            else putchar((int)ch);
            break;
        }
    }
    putchar('"');
}

static void print_bool(unsigned value)
{
    fputs(value != 0u ? "true" : "false", stdout);
}

static int parse_u32(const char *text, uint32_t *out)
{
    char *end = NULL;
    unsigned long long parsed;
    if (text == NULL || text[0] == '\0' || text[0] == '-' || out == NULL) return -1;
    errno = 0;
    parsed = strtoull(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || parsed > UINT32_MAX) return -1;
    *out = (uint32_t)parsed;
    return 0;
}

static void print_thread_affinity_json(void)
{
    pl_tr_affinity_info info;
    if (pl_tr_affinity_query_current(&info) != 0) {
        fputs("{\"supported\":false,\"allowed_processors\":[]}", stdout);
        return;
    }
    fputs("{\"supported\":true,\"processor_group_count\":", stdout);
    printf("%u,\"current_group\":%u,\"allowed_processors\":[",
           info.processor_group_count, info.current_group);
    for (uint32_t i = 0u; i < info.processor_count; ++i) {
        if (i != 0u) putchar(',');
        printf("%u", info.logical_processors[i]);
    }
    fputs("]}", stdout);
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
    fputs("},\"thread_affinity\":", stdout);
    print_thread_affinity_json();
    fputs("}}\n", stdout);
    return ferror(stdout) ? 1 : 0;
}

static int run_suite(unsigned repeat, int affinity_requested,
                     uint32_t affinity_group, uint32_t affinity_cpu)
{
    pl_suite_result results[WORKBENCH_MAX_REPEAT];
    pl_suite_result warmup;
    pl_tr_affinity_lease lease;
    unsigned index;
    int affinity_applied = 0;
    int run_status = 1;

    pl_tr_affinity_lease_init(&lease);
    if (affinity_requested) {
        const pl_processor_control_status admitted =
            pl_processor_control_operation_admit(PL_PROCESSOR_OP_SET_AFFINITY, 1, 1);
        if (admitted != PL_PROCESSOR_CONTROL_OK) {
            fprintf(stderr, "thread affinity request rejected: %s\n",
                    pl_processor_control_status_name(admitted));
            return 1;
        }
        if (pl_tr_affinity_preview(affinity_group, affinity_cpu) != 0) {
            fputs("requested processor is outside the calling thread's allowed CPU set\n", stderr);
            return 1;
        }
        if (pl_tr_affinity_apply_current(affinity_group, affinity_cpu, &lease) != 0) {
            fputs("operating system refused the scoped thread-affinity request\n", stderr);
            return 1;
        }
        affinity_applied = 1;
    }

    if (pl_processor_benchmark_suite(WORKBENCH_ITERATIONS,
                                     WORKBENCH_MEMORY_MIB,
                                     WORKBENCH_MEMORY_PASSES,
                                     &warmup) != 0) {
        fputs("processor benchmark warm-up failed\n", stderr);
        goto cleanup;
    }

    for (index = 0u; index < repeat; ++index) {
        if (pl_processor_benchmark_suite(WORKBENCH_ITERATIONS,
                                         WORKBENCH_MEMORY_MIB,
                                         WORKBENCH_MEMORY_PASSES,
                                         &results[index]) != 0) {
            fprintf(stderr, "processor benchmark run %u failed\n", index + 1u);
            goto cleanup;
        }
        if (!results[index].integrity_ok) {
            fprintf(stderr, "processor benchmark run %u failed its integrity check\n", index + 1u);
            goto cleanup;
        }
    }
    run_status = 0;

cleanup:
    if (affinity_applied && pl_tr_affinity_restore_current(&lease) != 0) {
        fputs("critical: could not restore the benchmark thread's previous CPU affinity\n", stderr);
        run_status = 1;
    }
    if (run_status != 0) return 1;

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

    fputs("],\"integrity_ok\":true,\"thread_affinity\":", stdout);
    if (affinity_requested) {
        fputs("{\"requested\":true,\"applied\":true,\"group\":", stdout);
        printf("%u,\"logical_processor\":%u,\"restored\":true,"
               "\"scope\":\"calling benchmark thread only\"}",
               affinity_group, affinity_cpu);
    } else {
        fputs("{\"requested\":false,\"applied\":false,"
              "\"scope\":\"calling benchmark thread only\"}", stdout);
    }
    fputs("}}\n", stdout);
    return ferror(stdout) ? 1 : 0;
}

static void print_usage(void)
{
    puts("Pytyliki Workbench native diagnostic CLI\n"
         "Usage:\n"
         "  pytyliki --profile --json\n"
         "  pytyliki --suite --repeat 1..10 --json\n"
         "  pytyliki --suite --repeat 1..10 --affinity-group N --affinity-cpu N --json\n"
         "  pytyliki --help\n"
         "\n"
         "Affinity is opt-in, applies only to the calling benchmark thread, and is restored\n"
         "after the bounded suite. Frequency, voltage, firmware and device settings are untouched.");
}

int main(int argc, char **argv)
{
    unsigned repeat = WORKBENCH_DEFAULT_REPEAT;
    uint32_t affinity_group = 0u;
    uint32_t affinity_cpu = 0u;
    int profile_requested = 0;
    int suite_requested = 0;
    int json_requested = 0;
    int affinity_group_set = 0;
    int affinity_cpu_set = 0;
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
                fputs("--repeat must be an integer from 1 through 10\n", stderr);
                return 2;
            }
            repeat = (unsigned)parsed;
        } else if (strcmp(argv[index], "--affinity-group") == 0 && index + 1 < argc) {
            if (parse_u32(argv[++index], &affinity_group) != 0) {
                fputs("--affinity-group must be an unsigned 32-bit integer\n", stderr);
                return 2;
            }
            affinity_group_set = 1;
        } else if (strcmp(argv[index], "--affinity-cpu") == 0 && index + 1 < argc) {
            if (parse_u32(argv[++index], &affinity_cpu) != 0) {
                fputs("--affinity-cpu must be an unsigned 32-bit integer\n", stderr);
                return 2;
            }
            affinity_cpu_set = 1;
        } else if (strcmp(argv[index], "--help") == 0) {
            print_usage();
            return 0;
        } else {
            fprintf(stderr, "unknown or incomplete option: %s\n", argv[index]);
            print_usage();
            return 2;
        }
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
    if (affinity_group_set != affinity_cpu_set) {
        fputs("--affinity-group and --affinity-cpu must be supplied together\n", stderr);
        return 2;
    }
    if (affinity_group_set && !suite_requested) {
        fputs("thread affinity can only be requested for --suite\n", stderr);
        return 2;
    }

    if (profile_requested) return print_profile_json();
    return run_suite(repeat, affinity_group_set, affinity_group, affinity_cpu);
}
