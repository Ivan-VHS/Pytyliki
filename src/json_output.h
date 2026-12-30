#ifndef PYTYLIKI_JSON_OUTPUT_H
#define PYTYLIKI_JSON_OUTPUT_H

#include <stdio.h>
#include "core.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Write one valid JSON string value. A null input is serialized as an empty string. */
int pl_json_write_string(FILE *output, const char *value);

/* Emit the canonical processor report to an already-open stream.
 * Returns 1 on success and 0 on any stream or argument error. */
int pl_json_write_report(FILE *output, const pl_cpu_info *cpu,
                         const pl_benchmark *benchmark, const pl_analysis *analysis);

#ifdef __cplusplus
}
#endif

#endif
