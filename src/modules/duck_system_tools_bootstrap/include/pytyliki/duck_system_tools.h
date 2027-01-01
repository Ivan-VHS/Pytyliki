#ifndef PYTYLIKI_DUCK_SYSTEM_TOOLS_H
#define PYTYLIKI_DUCK_SYSTEM_TOOLS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_DUCK_SYSTEM_TOOLS_ABI_V1 UINT32_C(1)
#define PL_DUCK_SYSTEM_TOOLS_CATALOG_SCHEMA "duck.system-programs.563.v1"
#define PL_DUCK_SYSTEM_TOOLS_UPSTREAM_CATALOG_COUNT UINT32_C(563)
#define PL_DUCK_SYSTEM_TOOLS_NATIVE_HANDLER_COUNT ((size_t)14u)
#define PL_DUCK_SYSTEM_TOOLS_MAX_ARGUMENTS ((size_t)0u)
#define PL_DUCK_SYSTEM_TOOLS_MAX_OUTPUT_BYTES ((size_t)65536u)
#define PL_DUCK_SYSTEM_TOOL_TARGET_LINUX UINT32_C(1)

enum {
    PL_DUCK_SYSTEM_TOOL_EFFECT_READ = UINT32_C(1) << 0,
    PL_DUCK_SYSTEM_TOOL_EFFECT_WRITE = UINT32_C(1) << 1,
    PL_DUCK_SYSTEM_TOOL_EFFECT_PRIVILEGED = UINT32_C(1) << 2
};

typedef enum pl_duck_system_tools_status_v1 {
    PL_DUCK_SYSTEM_TOOLS_OK = 0,
    PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT = 1,
    PL_DUCK_SYSTEM_TOOLS_NOT_FOUND = 2,
    PL_DUCK_SYSTEM_TOOLS_UNSUPPORTED_PLATFORM = 3,
    PL_DUCK_SYSTEM_TOOLS_PROVIDER_UNAVAILABLE = 4,
    PL_DUCK_SYSTEM_TOOLS_IO_ERROR = 5,
    PL_DUCK_SYSTEM_TOOLS_OUTPUT_ERROR = 6,
    PL_DUCK_SYSTEM_TOOLS_LIMIT_EXCEEDED = 7
} pl_duck_system_tools_status_v1;

typedef struct pl_duck_system_tool_descriptor_v1 {
    uint32_t abi_version;
    const char *program_id;
    const char *name;
    const char *domain;
    const char *required_capability;
    const char *native_operation;
    uint32_t effects;
    uint32_t target_mask;
    const char *maturity;
} pl_duck_system_tool_descriptor_v1;

typedef struct pl_duck_system_tools_writer_v1 {
    void *context;
    /* Return the number of bytes accepted, or SIZE_MAX on failure. */
    size_t (*write)(void *context, const char *bytes, size_t length);
} pl_duck_system_tools_writer_v1;

typedef struct pl_duck_system_tools_report_v1 {
    uint32_t struct_size;
    uint32_t status;
    uint32_t records_observed;
    uint32_t reserved;
    uint64_t value_a;
    uint64_t value_b;
} pl_duck_system_tools_report_v1;

/*
 * Read-only host probes for the existing Duck DKSYS catalog.
 * This is a temporary C11 bootstrap bridge, not the final Pytyliki runtime.
 * Every descriptor is explicitly read-only and Linux-host scoped.
 */
size_t pl_duck_system_tools_count_v1(void);

const pl_duck_system_tool_descriptor_v1 *
pl_duck_system_tools_at_v1(size_t index);

const pl_duck_system_tool_descriptor_v1 *
pl_duck_system_tools_find_v1(const char *program_id);

pl_duck_system_tools_status_v1 pl_duck_system_tools_dispatch_v1(
    const char *program_id,
    size_t argument_count,
    const char *const arguments[],
    const pl_duck_system_tools_writer_v1 *writer,
    pl_duck_system_tools_report_v1 *report);

const char *pl_duck_system_tools_status_code_v1(
    pl_duck_system_tools_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
