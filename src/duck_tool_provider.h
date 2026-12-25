#ifndef PYTYLIKI_DUCK_TOOL_PROVIDER_H
#define PYTYLIKI_DUCK_TOOL_PROVIDER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_DUCK_TOOL_PROVIDER_ABI_VERSION 1u
#define PL_DUCK_TOOL_MAX_ARGUMENT_BYTES 4096u

typedef enum {
    PL_DUCK_TOOL_OK = 0,
    PL_DUCK_TOOL_INVALID_ARGUMENT,
    PL_DUCK_TOOL_UNKNOWN_ID,
    PL_DUCK_TOOL_INVALID_ARGV,
    PL_DUCK_TOOL_CALLER_NOT_RUNNING,
    PL_DUCK_TOOL_CAPABILITY_DENIED,
    PL_DUCK_TOOL_OUTPUT_LIMIT
} pl_duck_tool_status;

typedef struct {
    const char *id;
    const char *executable;
    const char *fixed_argument;
    const char *fixed_argument_2;
    const char *required_capability;
    size_t argument_count;
    uint64_t maximum_output_bytes;
} pl_duck_tool_definition;

/*
 * Returns the immutable read-only provider catalogue. The returned storage
 * belongs to the library and remains valid for the process lifetime.
 */
const pl_duck_tool_definition *pl_duck_tool_catalog(size_t *count);

/*
 * Validates an argv-vector request without executing it or touching the host.
 * argv[0] is the executable name. The benchmark tool accepts one bounded
 * comma-separated sample string as argv[1]; its CLI performs numeric parsing.
 */
pl_duck_tool_status pl_duck_tool_admit(
    const char *id,
    const char *const argv[],
    size_t argument_count,
    const char *const grants[],
    size_t grant_count,
    int caller_running,
    uint64_t output_limit
);

const char *pl_duck_tool_status_name(pl_duck_tool_status status);

#ifdef __cplusplus
}
#endif

#endif
