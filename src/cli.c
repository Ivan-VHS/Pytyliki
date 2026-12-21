#include "core.h"
#include "division_cli.h"
#include "embedded.h"
#include "hw_rules.h"
#include "improvement.h"
#include "pipeline.h"
#include "policy.h"
#include "processor.h"
#include "processor_catalog.h"
#include "processor_languages_cli.h"
#include "processor_thread_recovery_cli.h"
#include "syntax_pie.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_unsigned(const char *text, unsigned minimum,
                          unsigned maximum, unsigned *out) {
    char *end = NULL;
    unsigned long value;
    if (text == NULL || text[0] == '\0' || text[0] == '-' || out == NULL) return -1;
    errno = 0;
    value = strtoul(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' ||
        value < minimum || value > maximum) return -1;
    *out = (unsigned)value;
    return 0;
}

static void print_usage(void) {
    puts("Pytyliki C11 workstation");
    puts("Usage:");
    puts("  pytyliki [--profile] [--benchmark] [--suite] [--repeat N]");
    puts("  pytyliki --review-processor FILE [--json REPORT.json]");
    puts("  pytyliki --pipeline [--target c11|c23]");
    puts("  pytyliki --policy-check ROLE ACTION");
    puts("  pytyliki --processor-catalog | --improvement-plan | --syntax-pie | --hw-rules");
    puts("  pytyliki --language catalog|show|detect|inspect|target|plan ...");
    puts("  pytyliki --thread-recovery FILE.csv | --thread-recovery-demo");
    puts("  pytyliki --embedded profiles|profile ID|budget ID ...");
    puts("  pytyliki --divide INTEGER INTEGER | --partition ITEMS WORKERS [MIN_GRAIN]");
    puts("All inspection and planning commands are read-only; no host tuning is performed.");
}

static int print_profile(void) {
    pl_processor_snapshot snapshot;
    if (pl_processor_scan(&snapshot) != 0) {
        fputs("Processor scan failed.\n", stderr);
        return 1;
    }
    printf("Architecture: %s\nCPU: %s\nVendor: %s\nLogical processors: %u\n",
           snapshot.architecture, snapshot.base.model, snapshot.base.vendor,
           snapshot.base.logical_cpus);
    printf("Family/model: %u/%u\nPhysical memory: %" PRIu64
           " MiB | available: %" PRIu64 " MiB\n",
           snapshot.base.family, snapshot.base.model_id,
           snapshot.physical_memory_mib, snapshot.available_memory_mib);
    printf("ISA: SSE2=%u SSE4.2=%u AVX-HW=%u OSXSAVE=%u AVX-OS=%u "
           "AVX=%u AVX2=%u AVX512F=%u AES=%u FMA=%u virtualization=%u\n",
           snapshot.sse2, snapshot.sse42, snapshot.avx_hw, snapshot.osxsave,
           snapshot.avx_os_state, snapshot.avx, snapshot.avx2,
           snapshot.avx512f, snapshot.aes, snapshot.fma,
           snapshot.virtualization);
    return 0;
}

static int print_benchmark(void) {
    pl_benchmark benchmark;
    if (pl_run_benchmark(UINT64_C(10000000), &benchmark) != 0) {
        fputs("Benchmark rejected or failed.\n", stderr);
        return 1;
    }
    printf("Benchmark: %" PRIu64 " iterations, %.3f ms, %.1f iterations/ms\n",
           benchmark.iterations, benchmark.elapsed_ms, benchmark.score);
    return 0;
}

static int print_suite(unsigned passes) {
    pl_suite_result result;
    if (pl_processor_benchmark_suite(UINT64_C(12000000), 8u, passes, &result) != 0) {
        fputs("Processor benchmark suite failed.\n", stderr);
        return 1;
    }
    printf("Suite: integer %.2f ms | memory %.2f ms | matrix %.2f ms | "
           "checksum %" PRIu64 " | integrity %s\n",
           result.integer_ms, result.memory_ms, result.matrix_ms,
           result.checksum, result.integrity_ok ? "PASS" : "FAIL");
    return result.integrity_ok ? 0 : 1;
}

static void print_processor_catalog(void) {
    const size_t count = pl_processor_catalog_count();
    puts("Processor inspection rules:");
    for (size_t i = 0u; i < count; ++i) {
        pl_processor_rule rule;
        if (pl_processor_catalog_get(i, &rule) == 0) {
            printf("%-24s | %-18s | %s | human-review=%s\n",
                   rule.id, pl_processor_domain_name(rule.domain), rule.title,
                   rule.requires_human_review ? "yes" : "no");
        }
    }
}

static void print_improvement_plan(void) {
    const pl_improvement_capability *items = NULL;
    const size_t count = pl_improvement_catalog(&items);
    puts("Recursive improvement capability matrix:");
    for (size_t i = 0u; i < count; ++i) {
        printf("%02u | %-16s | %-16s | %s\\n",
               items[i].id, items[i].engineering,
               items[i].optimization, items[i].automation);
    }
    puts("Lifecycle: observe -> diagnose -> propose -> implement -> verify -> review -> integrate.");
    puts("The plan is advisory; it does not rewrite code, change hardware or merge changes.");
}

static void print_syntax_pie(void) {
    const pl_syntax_pie_layer *items = NULL;
    const size_t count = pl_syntax_pie_catalog(&items);
    puts("Syntax-pie hierarchy:");
    for (size_t i = 0u; i < count; ++i) {
        printf("%02u | %-22s | %-18s | %-18s | %s\\n",
               items[i].id, items[i].function_name, items[i].room_name,
               items[i].level_name, items[i].operation);
    }
}

static int print_hardware_rules(void) {
    const pl_hw_metrics metrics = {0};
    pl_hw_report report;
    if (pl_hw_evaluate(&metrics, &report) != 0) {
        fputs("Hardware rule evaluation failed.\n", stderr);
        return 1;
    }
    printf("Implemented hardware rules evaluated: %zu\n", report.rules_evaluated);
    puts("No profiler input was supplied; these are evidence/process checks, not live measurements.");
    for (size_t i = 0u; i < report.findings_count; ++i) {
        const pl_hw_finding *finding = &report.findings[i];
        printf("[%03u] %s / %s: %s\n  %s\n",
               finding->id, pl_hw_domain_name(finding->domain),
               pl_hw_severity_name(finding->severity), finding->title,
               finding->recommendation);
    }
    return 0;
}

static int print_pipeline(pl_pipeline_target target) {
    pl_pipeline_plan plan;
    if (pl_pipeline_build(target, &plan) != 0) {
        fputs("Pipeline target is not supported.\n", stderr);
        return 2;
    }
    printf("Reference build plan for %s (%zu stages)\n",
           pl_pipeline_target_name(target), plan.stage_count);
    for (size_t i = 0u; i < plan.stage_count; ++i) {
        printf("%02zu | %s\n", i + 1u, pl_pipeline_stage_name(plan.stages[i]));
    }
    printf("deterministic=%s semantic-equivalence=%s human-review=%s\n",
           plan.deterministic ? "yes" : "no",
           plan.semantic_equivalence_required ? "required" : "not-required",
           plan.human_review_required ? "required" : "not-required");
    puts("This is a reference plan; it does not compile or execute source code.");
    return 0;
}

int main(int argc, char **argv) {
    int show_profile = 0;
    int run_benchmark = 0;
    int run_suite = 0;
    int show_processor_catalog = 0;
    int show_improvement = 0;
    int show_syntax_pie = 0;
    int show_hw_rules = 0;
    int show_pipeline = 0;
    int have_policy_check = 0;
    const char *review_path = NULL;
    const char *json_path = NULL;
    unsigned suite_passes = 4u;
    pl_pipeline_target pipeline_target = PL_TARGET_C11;
    pl_role policy_role = PL_ROLE_VIEWER;
    pl_action policy_action = PL_ACTION_READ;
    pl_cpu_info cpu = {0};
    pl_benchmark benchmark = {0};
    pl_analysis analysis = {0};
    char details[8192] = {0};
    int have_cpu = 0;

    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        print_usage();
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "--language") == 0)
        return pl_language_cli(argc - 1, argv + 1);
    if (argc > 1 && strcmp(argv[1], "--thread-recovery-demo") == 0 && argc == 2)
        return pl_thread_recovery_demo_cli();
    if (argc > 1 && strcmp(argv[1], "--thread-recovery") == 0 && argc == 3)
        return pl_thread_recovery_cli(argv[2]);
    if (argc > 1 && strcmp(argv[1], "--embedded") == 0)
        return pl_embedded_cli(argc - 1, argv + 1);

    if (argc > 1) {
        const int division_status = pl_division_cli(argc, argv);
        if (division_status >= 0) return division_status;
    }

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--profile") == 0 || strcmp(argv[i], "--capabilities") == 0) {
            show_profile = 1;
        } else if (strcmp(argv[i], "--benchmark") == 0) {
            run_benchmark = 1;
        } else if (strcmp(argv[i], "--suite") == 0) {
            run_suite = 1;
        } else if (strcmp(argv[i], "--repeat") == 0 && i + 1 < argc) {
            if (parse_unsigned(argv[++i], 1u, 100u, &suite_passes) != 0) {
                fputs("Repeat count must be in 1..100.\n", stderr);
                return 2;
            }
            run_suite = 1;
        } else if (strcmp(argv[i], "--processor-catalog") == 0) {
            show_processor_catalog = 1;
        } else if (strcmp(argv[i], "--improvement-plan") == 0) {
            show_improvement = 1;
        } else if (strcmp(argv[i], "--syntax-pie") == 0) {
            show_syntax_pie = 1;
        } else if (strcmp(argv[i], "--hw-rules") == 0) {
            show_hw_rules = 1;
        } else if (strcmp(argv[i], "--pipeline") == 0) {
            show_pipeline = 1;
        } else if (strcmp(argv[i], "--target") == 0 && i + 1 < argc) {
            const char *value = argv[++i];
            if (strcmp(value, "c11") == 0) pipeline_target = PL_TARGET_C11;
            else if (strcmp(value, "c23") == 0) pipeline_target = PL_TARGET_C23;
            else {
                fputs("Target must be c11 or c23.\n", stderr);
                return 2;
            }
        } else if (strcmp(argv[i], "--policy-check") == 0 && i + 2 < argc) {
            if (pl_policy_parse_role(argv[++i], &policy_role) != 0 ||
                pl_policy_parse_action(argv[++i], &policy_action) != 0) {
                fputs("Unknown policy role or action.\n", stderr);
                return 2;
            }
            have_policy_check = 1;
        } else if ((strcmp(argv[i], "--review-processor") == 0 ||
                    strcmp(argv[i], "--analyze") == 0) && i + 1 < argc) {
            review_path = argv[++i];
        } else if (strcmp(argv[i], "--json") == 0 && i + 1 < argc) {
            json_path = argv[++i];
        } else {
            fprintf(stderr, "Unknown or incomplete option: %s\n", argv[i]);
            print_usage();
            return 2;
        }
    }

    if (show_profile || run_benchmark || run_suite || review_path != NULL ||
        json_path != NULL) {
        if (pl_cpu_profile(&cpu) != 0) {
            fputs("Processor profile failed.\n", stderr);
            return 1;
        }
        have_cpu = 1;
    }
    if (show_profile && print_profile() != 0) return 1;
    if (run_benchmark) {
        if (pl_run_benchmark(UINT64_C(10000000), &benchmark) != 0) {
            fputs("Benchmark failed.\n", stderr);
            return 1;
        }
        printf("Benchmark: %" PRIu64 " iterations, %.3f ms, %.1f iterations/ms\n",
               benchmark.iterations, benchmark.elapsed_ms, benchmark.score);
    }
    if (run_suite && print_suite(suite_passes) != 0) return 1;
    if (review_path != NULL) {
        if (pl_analyze_file(review_path, &analysis, details, sizeof(details)) != 0) {
            fprintf(stderr, "Could not inspect source: %s\n", review_path);
            return 1;
        }
        printf("Source review: %u file(s), %u finding(s), %u read error(s)\n%s",
               analysis.files_scanned, analysis.findings, analysis.read_errors, details);
    }
    if (json_path != NULL) {
        if (!have_cpu || pl_write_json(json_path, &cpu, &benchmark, &analysis) != 0) {
            fprintf(stderr, "Could not write JSON report: %s\n", json_path);
            return 1;
        }
        printf("JSON report: %s\n", json_path);
    }
    if (show_processor_catalog) print_processor_catalog();
    if (show_improvement) print_improvement_plan();
    if (show_syntax_pie) print_syntax_pie();
    if (show_hw_rules && print_hardware_rules() != 0) return 1;
    if (show_pipeline && print_pipeline(pipeline_target) != 0) return 1;
    if (have_policy_check) {
        const int allowed = pl_policy_authorize(policy_role, policy_action);
        printf("Authorization: %s (role=%s, action=%s)\n",
               allowed ? "ALLOW" : "DENY",
               pl_policy_role_name(policy_role), pl_policy_action_name(policy_action));
        if (!allowed) return 3;
    }
    if (argc == 1) {
        if (print_profile() != 0) return 1;
        return print_benchmark();
    }
    if (!show_profile && !run_benchmark && !run_suite &&
        !show_processor_catalog && !show_improvement && !show_syntax_pie &&
        !show_hw_rules && !show_pipeline && !have_policy_check &&
        review_path == NULL && json_path == NULL) {
        print_usage();
        return 0;
    }
    return 0;
}
