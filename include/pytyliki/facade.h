#ifndef PYTYLIKI_FACADE_H
#define PYTYLIKI_FACADE_H

#include "processor.h"
#include "pipeline.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One application entry point routes all processor/workflow facade actions. */
typedef enum {
    PL_FACADE_INSPECT_HOST = 1,
    PL_FACADE_INSPECT_ARM,
    PL_FACADE_RUN_MEASUREMENT,
    PL_FACADE_BUILD_PLAN
} pl_facade_operation;

typedef struct {
    pl_facade_operation operation;
    union {
        struct {
            uint64_t iterations;
            unsigned memory_mib;
            unsigned passes;
        } measurement;
        struct {
            pl_pipeline_target target;
        } plan;
    } input;
} pl_facade_request;

typedef struct {
    int status;
    union {
        pl_processor_snapshot host;
        pl_processor_arm_capabilities arm;
        pl_suite_result measurement;
        pl_pipeline_plan plan;
    } output;
} pl_facade_response;

int pl_facade_execute(const pl_facade_request *request,
                      pl_facade_response *response);

#ifdef __cplusplus
}
#endif
#endif
