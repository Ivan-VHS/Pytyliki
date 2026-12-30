#include "pytyliki/facade.h"

#include <assert.h>
#include <string.h>

int main(void) {
    pl_facade_request request;
    pl_facade_response response;

    memset(&request, 0, sizeof request);
    request.operation = PL_FACADE_INSPECT_HOST;
    assert(pl_facade_execute(&request, &response) == 0);
    assert(response.output.host.architecture[0] != '\0');

    request.operation = PL_FACADE_INSPECT_ARM;
    assert(pl_facade_execute(&request, &response) == 0);

    request.operation = PL_FACADE_RUN_MEASUREMENT;
    request.input.measurement.iterations = 1u;
    request.input.measurement.memory_mib = 1u;
    request.input.measurement.passes = 1u;
    assert(pl_facade_execute(&request, &response) == 0);
    assert(response.output.measurement.iterations == 1u);
    assert(response.output.measurement.integrity_ok != 0);

    request.operation = PL_FACADE_BUILD_PLAN;
    request.input.plan.target = PL_TARGET_C11;
    assert(pl_facade_execute(&request, &response) == 0);
    assert(response.output.plan.stage_count > 0u);

    request.operation = (pl_facade_operation)99;
    assert(pl_facade_execute(&request, &response) != 0);
    assert(pl_facade_execute(NULL, &response) != 0);
    assert(pl_facade_execute(&request, NULL) != 0);
    return 0;
}
