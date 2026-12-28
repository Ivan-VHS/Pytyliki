#include "facade.h"

/* These functions intentionally contain no second implementation of the domain
 * rules. They route application callers to the canonical processor services. */
int pl_facade_inspect_host(pl_processor_snapshot *out) {
    return pl_processor_scan(out);
}

int pl_facade_inspect_arm(pl_processor_arm_capabilities *out) {
    return pl_processor_arm_scan(out);
}

int pl_facade_run_measurement(uint64_t iterations, unsigned memory_mib,
                              unsigned passes, pl_suite_result *out) {
    return pl_processor_benchmark_suite(iterations, memory_mib, passes, out);
}

int pl_facade_build_plan(pl_pipeline_target target, pl_pipeline_plan *out) {
    return pl_pipeline_build(target, out);
}
