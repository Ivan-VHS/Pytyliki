#ifndef PYTYLIKI_IR_H
#define PYTYLIKI_IR_H

#include "pytyliki_source.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_IR_ABI_V1 UINT32_C(1)
#define PYTYLIKI_IR_MAX_OUTPUT_BYTES UINT32_C(65536)

typedef enum pytyliki_ir_status_v1 {
    PYTYLIKI_IR_OK = 0,
    PYTYLIKI_IR_INVALID_ARGUMENT = 1,
    PYTYLIKI_IR_INVALID_MODULE = 2,
    PYTYLIKI_IR_OUTPUT_LIMIT = 3
} pytyliki_ir_status_v1;

typedef struct pytyliki_ir_report_v1 {
    uint32_t struct_size;
    uint32_t status;
    uint32_t function_index;
    uint32_t operation_index;
    size_t bytes_written;
    char message[128];
} pytyliki_ir_report_v1;

/*
 * Lower a validated Pytyliki Core v1 module into deterministic typed,
 * single-block SSA text. The caller owns output storage. This routine
 * allocates nothing, performs no I/O and never executes generated code.
 *
 * The current source grammar has straight-line function bodies only, so
 * each function lowers to one entry block. Branch parameters and multi-block
 * control flow are intentionally not fabricated by this v1 lowerer.
 */
pytyliki_ir_status_v1 pytyliki_ir_emit_v1(
    const pytyliki_source_module_v1 *module,
    char *output,
    size_t output_capacity,
    pytyliki_ir_report_v1 *report);

const char *pytyliki_ir_status_code_v1(pytyliki_ir_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
