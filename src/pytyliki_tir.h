#ifndef PYTYLIKI_TIR_H
#define PYTYLIKI_TIR_H

#include <stddef.h>
#include <stdint.h>

#include "pytyliki_source.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_TIR_ABI_V1 UINT32_C(1)
#define PYTYLIKI_TIR_NO_SLOT UINT32_MAX
#define PYTYLIKI_TIR_MAX_FUNCTIONS PYTYLIKI_SOURCE_MAX_FUNCTIONS
#define PYTYLIKI_TIR_MAX_INSTRUCTIONS PYTYLIKI_SOURCE_MAX_OPERATIONS
#define PYTYLIKI_TIR_MAX_SLOTS (PYTYLIKI_SOURCE_MAX_PARAMETERS + PYTYLIKI_SOURCE_MAX_LOCALS)
#define PYTYLIKI_TIR_FLAG_RETURN_RESULT UINT32_C(1)

typedef enum pytyliki_tir_status_v1 {
    PYTYLIKI_TIR_OK = 0,
    PYTYLIKI_TIR_INVALID_ARGUMENT = 1,
    PYTYLIKI_TIR_LIMIT_EXCEEDED = 2,
    PYTYLIKI_TIR_BAD_VERSION = 3,
    PYTYLIKI_TIR_BAD_NAME = 4,
    PYTYLIKI_TIR_BAD_SPAN = 5,
    PYTYLIKI_TIR_BAD_TYPE = 6,
    PYTYLIKI_TIR_BAD_OPERAND = 7,
    PYTYLIKI_TIR_BAD_RESULT = 8,
    PYTYLIKI_TIR_BAD_EFFECT = 9,
    PYTYLIKI_TIR_BAD_CALL = 10,
    PYTYLIKI_TIR_RECURSION = 11,
    PYTYLIKI_TIR_BAD_CONTROL_FLOW = 12
} pytyliki_tir_status_v1;

typedef enum pytyliki_tir_operand_kind_v1 {
    PYTYLIKI_TIR_OPERAND_NONE = 0,
    PYTYLIKI_TIR_OPERAND_SLOT = 1,
    PYTYLIKI_TIR_OPERAND_INTEGER = 2,
    PYTYLIKI_TIR_OPERAND_STRING = 3,
    PYTYLIKI_TIR_OPERAND_BOOLEAN = 4,
    PYTYLIKI_TIR_OPERAND_MEMORY_ORDER = 5
} pytyliki_tir_operand_kind_v1;

typedef enum pytyliki_tir_opcode_v1 {
    PYTYLIKI_TIR_OP_INTRINSIC = 1,
    PYTYLIKI_TIR_OP_FUNCTION_CALL = 2,
    PYTYLIKI_TIR_OP_RETURN_VALUE = 3,
    PYTYLIKI_TIR_OP_RETURN_UNIT = 4
} pytyliki_tir_opcode_v1;

typedef struct pytyliki_tir_operand_v1 {
    uint32_t kind;
    uint32_t type;
    uint32_t slot;
    uint32_t reserved;
    uint64_t immediate;
    char text[PYTYLIKI_SOURCE_TEXT_CAP];
} pytyliki_tir_operand_v1;

typedef struct pytyliki_tir_instruction_v1 {
    uint32_t opcode;
    uint32_t flags;
    uint32_t intrinsic_id;
    uint32_t callee_index;
    uint32_t result_type;
    uint32_t result_slot;
    uint32_t operand_count;
    uint32_t reserved;
    pytyliki_source_span_v1 span;
    pytyliki_tir_operand_v1 operands[PYTYLIKI_SOURCE_MAX_ARGUMENTS];
} pytyliki_tir_instruction_v1;

typedef struct pytyliki_tir_function_v1 {
    char name[PYTYLIKI_SOURCE_NAME_CAP];
    uint32_t return_type;
    uint32_t effects;
    uint32_t is_comptime;
    uint32_t parameter_count;
    uint32_t local_count;
    uint32_t slot_count;
    uint32_t instruction_count;
    pytyliki_source_span_v1 span;
    uint32_t parameter_types[PYTYLIKI_SOURCE_MAX_PARAMETERS];
    uint32_t local_types[PYTYLIKI_SOURCE_MAX_LOCALS];
    pytyliki_tir_instruction_v1 instructions[PYTYLIKI_TIR_MAX_INSTRUCTIONS];
} pytyliki_tir_function_v1;

typedef struct pytyliki_tir_module_v1 {
    uint32_t struct_size;
    uint32_t abi_version;
    uint32_t function_count;
    uint32_t instruction_count;
    uint32_t source_bytes;
    char module_name[PYTYLIKI_SOURCE_PATH_CAP];
    char target[PYTYLIKI_SOURCE_NAME_CAP];
    pytyliki_tir_function_v1 functions[PYTYLIKI_TIR_MAX_FUNCTIONS];
} pytyliki_tir_module_v1;

typedef struct pytyliki_tir_report_v1 {
    uint32_t struct_size;
    uint32_t status;
    uint32_t function_index;
    uint32_t instruction_index;
    pytyliki_source_span_v1 span;
    char message[160];
} pytyliki_tir_report_v1;

/* Build and verify a fixed-capacity typed IR from the checked Core v1 AST. */
pytyliki_tir_status_v1 pytyliki_tir_build_v1(
    const pytyliki_source_module_v1 *source_module,
    size_t source_bytes,
    pytyliki_tir_module_v1 *output,
    pytyliki_tir_report_v1 *report);

pytyliki_tir_status_v1 pytyliki_tir_verify_v1(
    const pytyliki_tir_module_v1 *module,
    pytyliki_tir_report_v1 *report);

const char *pytyliki_tir_status_name_v1(pytyliki_tir_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
