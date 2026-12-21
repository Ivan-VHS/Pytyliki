#include "core.h"
#include "division_cli.h"
#include "processor.h"
#include "improvement.h"
#include "hw_rules.h"
#include "improvement.h"
#include "pipeline.h"
#include "policy.h"
#include "processor.h"
#include "processor_catalog.h"
#include "processor_languages_cli.h"
#include "processor_thread_recovery_cli.h"
#include "syntax_pie.h"
#include "berry_core.h"
#include "ironclad_systems.h"
#include "architecture_atlas.h"
#include "systems_accel.h"
#include "trimatrix_autoforge.h"
#include "embedded.h"
#include "json_output.h"
#include "errors.h"
#include "processor_languages_cli.h"
#include "ras_evidence.h"
#include "ras_provider_cli.h"
#include "processor_thread_recovery_cli.h"
#include <stdio.h>
#include <inttypes.h>
#include <math.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static void print_json_string(FILE *out, const char *value) {
    (void)pl_json_write_string(out, value);
}

static int compare_doubles(const void *left, const void *right) {
    const double a = *(const double *)left;
    const double b = *(const double *)right;
    return (a > b) - (a < b);
}

static double median_of(const double *values, size_t count) {
    double ordered[100];
    if (!values || count == 0u || count > 100u) return 0.0;
    memcpy(ordered, values, count * sizeof(*values));
    qsort(ordered, count, sizeof(*ordered), compare_doubles);
    return count % 2u
        ? ordered[count / 2u]
        : (ordered[count / 2u - 1u] + ordered[count / 2u]) * 0.5;
}

static void print_profile_json(FILE *out, const pl_processor_snapshot *snapshot) {
    fputs("\"profile\":{\"architecture\":", out);
    print_json_string(out, snapshot->architecture);
    fputs(",\"cpu\":", out);
    print_json_string(out, snapshot->base.model);
    fputs(",\"vendor\":", out);
    print_json_string(out, snapshot->base.vendor);
    fprintf(out,
        ",\"logical_processors\":%u,\"family\":%u,\"model_id\":%u,"
        "\"physical_memory_mib\":%llu,\"available_memory_mib\":%llu,"
        "\"isa\":{\"sse2\":%s,\"sse4_2\":%s,\"avx_hardware\":%s,"
        "\"osxsave\":%s,\"avx_usable\":%s,\"avx2_usable\":%s,"
        "\"avx512f_usable\":%s,\"aes\":%s,\"fma_usable\":%s,"
        "\"virtualization\":%s}}",
        snapshot->base.logical_cpus, snapshot->base.family, snapshot->base.model_id,
        (unsigned long long)snapshot->physical_memory_mib,
        (unsigned long long)snapshot->available_memory_mib,
        snapshot->sse2 ? "true" : "false",
        snapshot->sse42 ? "true" : "false",
        snapshot->avx_hw ? "true" : "false",
        snapshot->osxsave ? "true" : "false",
        snapshot->avx ? "true" : "false",
        snapshot->avx2 ? "true" : "false",
        snapshot->avx512f ? "true" : "false",
        snapshot->aes ? "true" : "false",
        snapshot->fma ? "true" : "false",
        snapshot->virtualization ? "true" : "false");
}

static void print_suite_json(FILE *out, const pl_suite_result *runs,
                             unsigned repeat, unsigned warmup_count) {
    double integer_ms[100], memory_ms[100], matrix_ms[100];
    double integer_sum = 0.0, memory_sum = 0.0, matrix_sum = 0.0;
    double integer_min = HUGE_VAL, integer_max = 0.0;
    double integer_stddev = 0.0;
    unsigned measured = repeat - warmup_count;
    for (unsigned i = 0u; i < repeat; ++i) {
        integer_ms[i] = runs[i].integer_ms;
        memory_ms[i] = runs[i].memory_ms;
        matrix_ms[i] = runs[i].matrix_ms;
        if (i >= warmup_count) {
            integer_sum += runs[i].integer_ms;
            memory_sum += runs[i].memory_ms;
            matrix_sum += runs[i].matrix_ms;
            if (runs[i].integer_ms < integer_min) integer_min = runs[i].integer_ms;
            if (runs[i].integer_ms > integer_max) integer_max = runs[i].integer_ms;
        }
    }
    if (measured > 0u) {
        const double mean = integer_sum / measured;
        for (unsigned i = warmup_count; i < repeat; ++i) {
            const double difference = runs[i].integer_ms - mean;
            integer_stddev += difference * difference;
        }
        integer_stddev = measured > 1u
            ? sqrt(integer_stddev / (measured - 1u)) : 0.0;
    }
    fputs("\"suite\":{\"schema\":\"pytyliki.suite.v1\",", out);
    fprintf(out, "\"repeat\":%u,\"warmup_runs\":%u,\"measured_runs\":%u,\"runs\":[",
            repeat, warmup_count, measured);
    for (unsigned i = 0u; i < repeat; ++i) {
        if (i != 0u) fputc(',', out);
        fprintf(out,
            "{\"run\":%u,\"warmup\":%s,\"iterations\":%llu,"
            "\"memory_mib\":%u,\"passes\":%u,\"integer_ms\":%.6f,"
            "\"memory_ms\":%.6f,\"matrix_ms\":%.6f,\"checksum\":%llu,"
            "\"integrity_ok\":%s}",
            i + 1u, i < warmup_count ? "true" : "false",
            (unsigned long long)runs[i].iterations, runs[i].memory_mib,
            runs[i].passes, runs[i].integer_ms, runs[i].memory_ms,
            runs[i].matrix_ms, (unsigned long long)runs[i].checksum,
            runs[i].integrity_ok ? "true" : "false");
    }
    fprintf(out,
        "],\"statistics\":{\"integer_ms\":{\"minimum\":%.6f,\"maximum\":%.6f,"
        "\"mean\":%.6f,\"median\":%.6f,\"sample_stddev\":%.6f,"
        "\"coefficient_of_variation\":%.6f},"
        "\"memory_ms\":{\"mean\":%.6f,\"median\":%.6f},"
        "\"matrix_ms\":{\"mean\":%.6f,\"median\":%.6f}},"
        "\"timing_note\":\"Host-dependent wall-clock measurements; not a guaranteed performance claim.\"}",
        integer_min, integer_max, integer_sum / measured,
        median_of(integer_ms + warmup_count, measured), integer_stddev,
        integer_sum > 0.0 ? integer_stddev / (integer_sum / measured) : 0.0,
        memory_sum / measured, median_of(memory_ms + warmup_count, measured),
        matrix_sum / measured, median_of(matrix_ms + warmup_count, measured));
}

static FILE *open_report_file(const char *path) {
#if defined(_MSC_VER)
    FILE *file = NULL;
    if (fopen_s(&file, path, "wb") != 0) return NULL;
    return file;
#else
    return fopen(path, "wb");
#endif
}

static void usage(void) {
    puts("Pytyliki Processor Systems Workstation 0.7.0\n"
         "Usage:\n"
         "  pytyliki [--profile] [--capabilities] [--benchmark] [--suite] [--e2k-profile]\n"
         "           [--improvement-plan] [--trimatrix [DEPTH]] [--syntax-pie] [--hw-rules] [--pipeline] [--processor-catalog] [--policy-check ROLE ACTION] [--evolve] [--evolution-rounds N] [--review-processor FILE] (alias: --analyze FILE) [--json FILE]\n"
         "  pytyliki --budget [--budget-amount UAH] [--budget-scenario weekly|groceries|transport|coffee|household|learning|reserve]\n"
         "           [--budget-set food|transport|household|digital|leisure|reserve UAH]\n"
         "  pytyliki --divide INTEGER INTEGER | --partition ITEMS WORKERS [MIN_GRAIN]\n"
         "  pytyliki --partition-auto ITEMS [MIN_GRAIN]\n"
         "  pytyliki --thread-recovery FILE.csv | --thread-recovery-demo | --ras-whea\n"
         "  pytyliki --ras-evidence JOURNAL.bin (poll and atomically persist OS RAS evidence)\n"
         "  pytyliki --embedded profiles|profile ID|budget ID TEXT RODATA DATA BSS STACK|template FILE.c\n"
         "  pytyliki --language catalog|show ID|detect FILE|inspect ID FILE|target ID ARCH|plan ID ARCH SOURCE OUTPUT\n"
         "Processor inspection is read-only. Measurements and workload planning are bounded.");
}
static void print_berry_core_catalog(void) {
    const pl_berry_core_command *items = NULL;
    size_t count = pl_berry_core_catalog(&items);
    puts("Berry processor-core command catalogue (dry-run planner):");
    for (size_t i = 0u; i < count; ++i)
        printf("%02u | %-12s | %-18s | %-28s | %s\n",
               (unsigned)i + 1u, items[i].name, items[i].virtue,
               items[i].operation, items[i].description);
    puts("No hardware interrupt, register write, affinity change, or firmware operation is performed.");
}
static int dispatch_berry_core(const char *name, unsigned core) {
    const pl_berry_core_command *items = NULL;
    size_t count = pl_berry_core_catalog(&items);
    pl_berry_core_request request;
    pl_berry_core_result result;
    size_t i;
    for (i = 0u; i < count; ++i)
        if (strcmp(items[i].name, name) == 0) break;
    if (i == count) { fprintf(stderr, "Unknown berry command: %s\n", name); return 2; }
    request.command = items[i].id;
    request.target_logical_core = core;
    if (pl_berry_core_dispatch(&request, &result) != 0) {
        fprintf(stderr, "Core command rejected: %s\n", result.detail[0] ? result.detail : "invalid request");
        return 2;
    }
    printf("%s -> logical core %u | %s | PLANNED ONLY | hardware modified: no\n",
           result.command_name, result.target_logical_core, result.operation);
    return 0;
}
static int budget_category_index(const char *name) { const char *names[] = {"food","transport","household","digital","leisure","reserve"}; for (int i=0;i<6;i++) if(strcmp(name,names[i])==0) return i; return -1; }
static int parse_i64(const char *s, int64_t *out) {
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

static void print_trimatrix(unsigned depth) {
    pl_tma_plan plan;
    pl_tma_step step;
    const pl_tma_cell *cells = NULL;
    size_t count = pl_tma_catalog(&cells);
    if (count != PL_TMA_CELL_COUNT || pl_tma_plan_init(&plan, depth) != 0) {
        fputs("TriMatrix depth must be 1..100.\n", stderr);
        return;
    }
    printf("TriMatrix AutoForge: 3 lines x 3 matrices x 3 stages | %u generations | %u steps\n",
           depth, pl_tma_plan_total(&plan));
    while (pl_tma_plan_next(&plan, &step) == 1)
        printf("%04u | generation %03u | %-8s | %-16s | %s\n",
               step.step, step.depth, pl_tma_line_name(step.cell.line),
               pl_tma_matrix_name(step.cell.matrix), step.cell.name);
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
    size_t count = pl_syntax_pie_catalog(&items);
    puts("Syntax-pie function layers (20 levels):");
    for (size_t i = 0u; i < count; ++i) {
        printf("%02u | %-22s | %-18s | %s\n", items[i].id,
               items[i].function_name, items[i].room_name, items[i].level_name);
        printf("     %s\n", items[i].operation);
    }
    puts("Lifecycle: observe -> diagnose -> propose -> implement -> verify -> evaluate -> review -> integrate -> learn -> improve-engine");
    printf("Evidence-gated iteration target: %llu (maximum %llu)\n",
           (unsigned long long)PL_IMPROVEMENT_DEFAULT_ITERATIONS,
           (unsigned long long)PL_IMPROVEMENT_MAX_ITERATIONS);
    puts("The 66,666,666x ambition is not a guaranteed multiplier; progress requires measured evidence.");
    puts("Integration requires human approval. This command displays the plan; it does not rewrite or merge code.");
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
    int profile=0,bench=0,capabilities=0,suite=0,improvement_plan=0,trimatrix=0,syntax_pie=0,hw_rules=0,pipeline=0,catalog=0,policy=0,evolve=0,berry_list=0,e2k_profile=0,systems=0,systems_lab=0,architectures=0; const char *architecture_name=NULL; const char *berry_name=NULL; unsigned berry_core=0u; const char *analyze=NULL,*json=NULL,*explain_code=NULL;
    int json_stdout=0;
    unsigned repeat=1u;
    pl_pipeline_target pipeline_target=PL_TARGET_C11; pl_role policy_role=PL_ROLE_VIEWER; pl_action policy_action=PL_ACTION_READ;
    unsigned evolution_rounds=8u;
    int budget=0, budget_set[PL_BUDGET_CATEGORY_COUNT]={0};
    int64_t budget_limit=500, budget_values[PL_BUDGET_CATEGORY_COUNT]={0};
    const char *budget_scenario="weekly";
    for(int i=1;i<argc;i++) {
        if(!strcmp(argv[i],"--profile")) profile=1;
        else if(!strcmp(argv[i],"--architectures")) architectures=1;
        else if(!strcmp(argv[i],"--systems-lab")) systems_lab=1;
        else if(!strcmp(argv[i],"--budget")) budget=1;
        else if(!strcmp(argv[i],"--budget-amount")&&i+1<argc) {
            if(parse_i64(argv[++i],&budget_limit)!=0 ||
               budget_limit<0 || budget_limit>PL_BUDGET_MAX_UAH) return 2;
            budget=1;
        }
        else if(!strcmp(argv[i],"--budget-scenario")&&i+1<argc) {
            budget_scenario=argv[++i]; budget=1;
        }
        else if(!strcmp(argv[i],"--budget-set")&&i+2<argc) {
            const int category=budget_category_index(argv[++i]);
            int64_t amount=0;
            if(category<0 || parse_i64(argv[++i],&amount)!=0 ||
               amount<0 || amount>PL_BUDGET_MAX_UAH) return 2;
            budget_set[category]=1; budget_values[category]=amount; budget=1;
        }
        else if(!strcmp(argv[i],"--explain")&&i+1<argc) explain_code=argv[++i];
        else if(!strcmp(argv[i],"--e2k-profile")) e2k_profile=1;
        else if(!strcmp(argv[i],"--capabilities")) capabilities=1;
        else if(!strcmp(argv[i],"--benchmark")) bench=1;
        else if(!strcmp(argv[i],"--suite")) suite=1;
        else if(!strcmp(argv[i],"--repeat")&&i+1<argc) {
            char *end=NULL;
            unsigned long n=strtoul(argv[++i],&end,10);
            if(!end||*end||n<1u||n>100u) {
                fprintf(stderr,"Repeat count must be 1..100.\n"); return 2;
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
        else if(!strcmp(argv[i],"--improvement-plan")) improvement_plan=1;
        else if(!strcmp(argv[i],"--hw-rules")) hw_rules=1;
        else if(!strcmp(argv[i],"--pipeline")) pipeline=1;
        else if(!strcmp(argv[i],"--processor-catalog")) catalog=1;
        else if(!strcmp(argv[i],"--evolve")) evolve=1;
        else if(!strcmp(argv[i],"--evolution-rounds")&&i+1<argc){char *end=NULL;unsigned long n=strtoul(argv[++i],&end,10);if(!end||*end||n<1u||n>PL_EVOLUTION_MAX_ROUNDS){fprintf(stderr,"Evolution rounds must be 1..%u.\n",PL_EVOLUTION_MAX_ROUNDS);return 2;}evolution_rounds=(unsigned)n;evolve=1;}
        else if(!strcmp(argv[i],"--target")&&i+1<argc){const char *v=argv[++i];if(!strcmp(v,"c11"))pipeline_target=PL_TARGET_C11;else if(!strcmp(v,"c23"))pipeline_target=PL_TARGET_C23;else return 2;}
        else if(!strcmp(argv[i],"--policy-check")&&i+2<argc){policy=1;if(pl_policy_parse_role(argv[++i],&policy_role)!=0||pl_policy_parse_action(argv[++i],&policy_action)!=0)return 2;}
        else if((!strcmp(argv[i],"--review-processor")||!strcmp(argv[i],"--analyze"))&&i+1<argc) analyze=argv[++i];
        else if(!strcmp(argv[i],"--json")) {
            if(i+1<argc && argv[i+1][0]!='-') json=argv[++i];
            else json_stdout=1;
        }
        else if(!strcmp(argv[i],"--help")){usage();return 0;}
        else {fprintf(stderr,"Unknown or incomplete option: %s\n",argv[i]);usage();return 2;}
    }
    if(e2k_profile) print_e2k_profile();
    if(berry_list) { print_berry_core_catalog(); if(argc==2) return 0; }
    if(berry_name) return dispatch_berry_core(berry_name,berry_core);
    if(systems) print_system_enhancements();
    if(systems_lab) print_systems_lab();
    if(architectures) print_architecture_atlas();
    if(architecture_name) return print_architecture_profile(architecture_name);
    if(explain_code!=NULL) {
        const pl_error_entry *entry=pl_error_find(explain_code);
        if(entry==NULL) {
            fprintf(stderr,"Unknown error code: %s\n",explain_code);
            return 2;
        }
        pl_error_print(stdout,entry);
    }
    if(budget) {
        pl_budget_plan plan;
        if(pl_budget_init(&plan,budget_limit)!=0 ||
           pl_budget_apply_scenario(&plan,budget_scenario)!=0) {
            fprintf(stderr,"Invalid budget scenario or limit.\n");
            return 2;
        }
        for(size_t category=0u;category<PL_BUDGET_CATEGORY_COUNT;++category) {
            if(budget_set[category] &&
               pl_budget_set_allocation(&plan,category,budget_values[category])!=0) {
                fprintf(stderr,"Invalid budget allocation.\n");
                return 2;
            }
        }
        pl_budget_print(stdout,&plan);
    }
    if(improvement_plan) print_improvement_plan();
    if(hw_rules) print_hw_report();
    if(pipeline||catalog||policy) print_foundations(pipeline,catalog,policy,pipeline_target,policy_role,policy_action);
    if(policy && !pl_policy_authorize(policy_role,policy_action)) return 3;
    if((improvement_plan || syntax_pie || trimatrix || e2k_profile ||
        architectures || systems_lab) && (argc==2 || (trimatrix && argc<=3))) return 0;
    if((budget || explain_code!=NULL) && !profile && !bench && !suite) return 0;
    if(!profile&&!bench&&!suite&&!capabilities&&!analyze&&!json&&!json_stdout&&!improvement_plan&&!trimatrix&&!syntax_pie&&!hw_rules&&!pipeline&&!catalog&&!policy&&!evolve&&!e2k_profile&&!architectures&&!systems_lab&&!budget&&explain_code==NULL){profile=1;bench=1;}
    pl_cpu_info cpu; pl_benchmark b={0}; pl_analysis a={0}; char details[8192]={0};

    if(pl_cpu_profile(&cpu)!=0)return 1;
    if(json_stdout) {
        pl_processor_snapshot snapshot;
        pl_suite_result runs[100];
        const unsigned warmup = suite && repeat>1u ? 1u : 0u;
        if(pl_processor_scan(&snapshot)!=0) return 1;
        if(suite) {
            for(unsigned run=0u;run<repeat;++run) {
                if(pl_processor_benchmark_suite(UINT64_C(12000000),8u,4u,&runs[run])!=0) {
                    fprintf(stderr,"Processor suite failed on run %u.\n",run+1u);
                    return 1;
                }
            }
        }
        fputs("{\"schema\":\"pytyliki.report.v1\",",stdout);
        if(profile || capabilities) print_profile_json(stdout,&snapshot);
        if(suite) {
            if(profile || capabilities) fputc(',',stdout);
            print_suite_json(stdout,runs,repeat,warmup);
        }
        fputs("}\n",stdout);
        return 0;
    }
    if((profile||capabilities))print_profile();
    if(bench){if(pl_run_benchmark(UINT64_C(10000000),&b)!=0)return 1;printf("Benchmark: %llu iterations, %.3f ms, %.1f iterations/ms\n",(unsigned long long)b.iterations,b.elapsed_ms,b.score);}
    if(suite){pl_suite_result sr;int rc=pl_processor_benchmark_suite(UINT64_C(12000000),8,4,&sr);if(rc!=0){fprintf(stderr,"Processor suite failed (%d).\n",rc);return 1;}printf("Suite: integer %.2f ms | memory %.2f ms | matrix %.2f ms | checksum %llu | integrity %s\n",sr.integer_ms,sr.memory_ms,sr.matrix_ms,(unsigned long long)sr.checksum,sr.integrity_ok?"PASS":"CHECK");}
    if(analyze){if(pl_analyze_file(analyze,&a,details,sizeof(details))!=0){fprintf(stderr,"Could not inspect processor source: %s\n",analyze);return 1;}printf("Processor implementation review: %u file(s), %u finding(s), %u read error(s)\n%s",a.files_scanned,a.findings,a.read_errors,details);}
    if(json){if(pl_write_json(json,&cpu,&b,&a)!=0){fprintf(stderr,"Could not write JSON report: %s\n",json);return 1;}printf("JSON report: %s\n",json);}
    if(evolve){
        pl_processor_snapshot snapshot;
        pl_evolution_input input={0};
        pl_evolution_report report;
        input.source_files=a.files_scanned;
        input.static_findings=a.findings;
        input.benchmark_samples=bench?1u:0u;
        input.baseline_iterations_per_ms=bench?b.score:0.0;
        if(pl_processor_scan(&snapshot)==0){
            input.architecture_known=strcmp(snapshot.architecture,"unknown")!=0?1u:0u;
            input.memory_mib=snapshot.physical_memory_mib>PL_EVOLUTION_MAX_MEMORY_MIB
                ? PL_EVOLUTION_MAX_MEMORY_MIB : (unsigned)snapshot.physical_memory_mib;
        }
        /* The CLI cannot certify external CI success, so the promotion gate stays held. */
        input.tests_passed=0u;
        if(pl_evolution_run(&input,evolution_rounds,&report)!=0){
            fprintf(stderr,"HyperFusion evaluation failed.\n");return 1;
        }
        printf("HyperFusion: %u round(s), %llu module calls, %llu directed interactions\n",
            report.rounds_completed,(unsigned long long)report.module_invocations,
            (unsigned long long)report.pairwise_interactions);
        printf("Readiness: %.2f/100 | synergy: %.2f | convergence: %s | promotion gate: %s\n",
            report.readiness_score,report.synergy_score,report.converged?"YES":"NO",
            report.gate_passed?"PASS":"HELD (CI test result required)");
    }
    return 0;
}
