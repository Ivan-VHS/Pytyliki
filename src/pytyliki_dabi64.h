#ifndef PYTYLIKI_DABI64_H
#define PYTYLIKI_DABI64_H

#include <stdio.h>

#include "pytyliki_tir.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum pytyliki_dabi64_status_v1 {
    PYTYLIKI_DABI64_OK = 0,
    PYTYLIKI_DABI64_INVALID_ARGUMENT = 1,
    PYTYLIKI_DABI64_UNSUPPORTED_IR = 2,
    PYTYLIKI_DABI64_INVALID_SYMBOL = 3,
    PYTYLIKI_DABI64_IO_ERROR = 4
} pytyliki_dabi64_status_v1;

typedef struct pytyliki_dabi64_report_v1 {
    uint32_t struct_size;
    uint32_t status;
    uint32_t function_index;
    uint32_t instruction_index;
    char message[160];
} pytyliki_dabi64_report_v1;

/*
 * Emit GNU x86-64 assembly implementing the qualified scalar-i64 subset of
 * DABI64 v1. The caller assembles the output with the target assembler.
 * The generated entry validates the call frame and writes results only on
 * success. It never issues a kernel syscall or grants a capability.
 */
pytyliki_dabi64_status_v1 pytyliki_dabi64_emit_asm_v1(
    const pytyliki_tir_module_v1 *module,
    FILE *output,
    pytyliki_dabi64_report_v1 *report);

const char *pytyliki_dabi64_status_name_v1(
    pytyliki_dabi64_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
