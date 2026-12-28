#ifndef PYTYLIKI_FACADE_H
#define PYTYLIKI_FACADE_H

#include "processor.h"
#include "pipeline.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Stable application entry points over the existing processor and planning APIs. */
int pl_facade_inspect_host(pl_processor_snapshot *out);
int pl_facade_inspect_arm(pl_processor_arm_capabilities *out);
int pl_facade_run_measurement(uint64_t iterations, unsigned memory_mib,
                              unsigned passes, pl_suite_result *out);
int pl_facade_build_plan(pl_pipeline_target target, pl_pipeline_plan *out);

#ifdef __cplusplus
}
#endif
#endif
