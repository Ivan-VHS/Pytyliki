#include "facade.h"

#include <assert.h>
#include <string.h>

int main(void) {
    pl_processor_snapshot host;
    pl_processor_arm_capabilities arm;
    pl_suite_result measurement;
    pl_pipeline_plan plan;

    memset(&host, 0, sizeof host);
    memset(&arm, 0, sizeof arm);
    memset(&measurement, 0, sizeof measurement);
    memset(&plan, 0, sizeof plan);

    assert(pl_facade_inspect_host(&host) == 0);
    assert(host.architecture[0] != '\0');
    assert(pl_facade_inspect_arm(&arm) == 0);

    assert(pl_facade_run_measurement(1u, 1u, 1u, &measurement) == 0);
    assert(measurement.iterations == 1u);
    assert(measurement.memory_mib == 1u);
    assert(measurement.passes == 1u);
    assert(measurement.integrity_ok != 0);

    assert(pl_facade_build_plan(PL_TARGET_C11, &plan) == 0);
    assert(plan.stage_count > 0u);
    assert(plan.target == PL_TARGET_C11);
    assert(pl_facade_build_plan((pl_pipeline_target)99, &plan) != 0);
    return 0;
}
