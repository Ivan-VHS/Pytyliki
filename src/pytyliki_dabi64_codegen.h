#ifndef PYTYLIKI_DABI64_CODEGEN_H
#define PYTYLIKI_DABI64_CODEGEN_H

#include "pytyliki_source.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PYTYLIKI_DABI64_CODEGEN_OK = 0,
    PYTYLIKI_DABI64_CODEGEN_INVALID_ARGUMENT = 1,
    PYTYLIKI_DABI64_CODEGEN_FUNCTION_NOT_FOUND = 2,
    PYTYLIKI_DABI64_CODEGEN_UNSUPPORTED_FUNCTION = 3,
    PYTYLIKI_DABI64_CODEGEN_ENCODER_FAILED = 4,
    PYTYLIKI_DABI64_CODEGEN_OBJECT_FAILED = 5
} pytyliki_dabi64_codegen_status_v1;

typedef struct {
    uint32_t struct_size;
    uint32_t status;
    uint32_t function_index;
    char message[160];
} pytyliki_dabi64_codegen_report_v1;

/*
 * Compile the bounded Core v1 scalar identity-function subset to a
 * DABI64-marked ELF64 ET_REL object. The caller owns all buffers.
 *
 * Supported source function:
 *   - one function with an explicit i64 return type;
 *   - one or more i64 parameters, no locals, no effects;
 *   - exactly one "return <parameter>;" statement.
 *
 * The DABI64 caller must validate the 48-byte call frame, argument count,
 * argument kinds/flags, pointer alignment and result pointer before entry.
 * The emitted function reads the selected argument payload from the
 * caller-owned frame, writes an I64 DuckValue and returns DUCK_STATUS_OK
 * in RAX. Unsupported source shapes are rejected; no code is executed here.
 */
pytyliki_dabi64_codegen_status_v1 pytyliki_dabi64_codegen_object_v1(
    const pytyliki_source_module_v1 *module,
    const char *function_name,
    uint8_t *output,
    size_t output_capacity,
    size_t *written,
    pytyliki_dabi64_codegen_report_v1 *report);

const char *pytyliki_dabi64_codegen_status_code_v1(
    pytyliki_dabi64_codegen_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
