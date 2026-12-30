#include "pytyliki/facade.h"

#include <string.h>

/*
 * Single public command boundary. The canonical implementations remain in
 * processor.c and pipeline.c; this function owns validation, dispatch and
 * response initialization so callers have one stable contract.
 */
int pl_facade_execute(const pl_facade_request *request,
                      pl_facade_response *response) {
    if (response == NULL) {
        return -1;
    }
    memset(response, 0, sizeof(*response));
    response->status = -1;

    if (request == NULL) {
        return response->status;
    }

    switch (request->operation) {
    case PL_FACADE_INSPECT_HOST:
        response->status = pl_processor_scan(&response->output.host);
        break;
    case PL_FACADE_INSPECT_ARM:
        response->status = pl_processor_arm_scan(&response->output.arm);
        break;
    case PL_FACADE_RUN_MEASUREMENT:
        response->status = pl_processor_benchmark_suite(
            request->input.measurement.iterations,
            request->input.measurement.memory_mib,
            request->input.measurement.passes,
            &response->output.measurement);
        break;
    case PL_FACADE_BUILD_PLAN:
        response->status = pl_pipeline_build(
            request->input.plan.target, &response->output.plan);
        break;
    default:
        response->status = -1;
        break;
    }
    return response->status;
}
