#ifndef PYTYLIKI_NATIVE_COMPILER_H
#define PYTYLIKI_NATIVE_COMPILER_H

#include <stddef.h>
#include <stdint.h>
#include "pytyliki_source.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_NATIVE_COMPILER_ABI_V1 UINT32_C(1)
#define PYTYLIKI_NATIVE_MAX_FUNCTIONS UINT32_C(16)
#define PYTYLIKI_NATIVE_MAX_BLOCKS UINT32_C(64)
#define PYTYLIKI_NATIVE_MAX_PARAMS UINT32_C(128)
#define PYTYLIKI_NATIVE_MAX_INSTS UINT32_C(256)
#define PYTYLIKI_NATIVE_MAX_ARGS UINT32_C(512)
#define PYTYLIKI_NATIVE_MAX_VREGS UINT32_C(256)
#define PYTYLIKI_NATIVE_MAX_CODE UINT32_C(8192)
#define PYTYLIKI_NATIVE_REF_NONE UINT32_C(0xFFFFFFFF)

typedef uint32_t pytyliki_native_ref_v1;

typedef enum pytyliki_native_status_v1 {
    PYTYLIKI_NATIVE_OK = 0,
    PYTYLIKI_NATIVE_INVALID_ARGUMENT = 1,
    PYTYLIKI_NATIVE_ARENA_EXHAUSTED = 2,
    PYTYLIKI_NATIVE_LIMIT_EXCEEDED = 3,
    PYTYLIKI_NATIVE_IR_INVALID = 4,
    PYTYLIKI_NATIVE_UNSUPPORTED = 5,
    PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL = 6,
    PYTYLIKI_NATIVE_RELOCATION_RANGE = 7,
    PYTYLIKI_NATIVE_OBJECT_INVALID = 8,
    PYTYLIKI_NATIVE_SOURCE_INVALID = 9
} pytyliki_native_status_v1;

typedef enum pytyliki_native_abi_v1 {
    PYTYLIKI_NATIVE_ABI_SYSV_AMD64 = 1,
    PYTYLIKI_NATIVE_ABI_WIN64 = 2
} pytyliki_native_abi_v1;

typedef enum pytyliki_native_object_v1 {
    PYTYLIKI_NATIVE_OBJECT_RAW = 0,
    PYTYLIKI_NATIVE_OBJECT_ELF64 = 1,
    PYTYLIKI_NATIVE_OBJECT_COFF64 = 2
} pytyliki_native_object_v1;

typedef enum pytyliki_native_type_v1 {
    PYTYLIKI_NATIVE_TYPE_INVALID = 0,
    PYTYLIKI_NATIVE_TYPE_BOOL,
    PYTYLIKI_NATIVE_TYPE_U32,
    PYTYLIKI_NATIVE_TYPE_U64,
    PYTYLIKI_NATIVE_TYPE_PTR
} pytyliki_native_type_v1;

typedef enum pytyliki_native_ir_op_v1 {
    PYTYLIKI_NATIVE_IR_CONST_U64 = 1,
    PYTYLIKI_NATIVE_IR_ADD_WRAP_U64 = 2,
    PYTYLIKI_NATIVE_IR_ROL_U64 = 3,
    PYTYLIKI_NATIVE_IR_ADD_SAT_U64 = 4
} pytyliki_native_ir_op_v1;

typedef enum pytyliki_native_term_v1 {
    PYTYLIKI_NATIVE_TERM_NONE = 0,
    PYTYLIKI_NATIVE_TERM_RET = 1,
    PYTYLIKI_NATIVE_TERM_BR = 2,
    PYTYLIKI_NATIVE_TERM_COND_BR = 3,
    PYTYLIKI_NATIVE_TERM_TRAP = 4
} pytyliki_native_term_v1;

typedef enum pytyliki_native_reloc_v1 {
    PYTYLIKI_NATIVE_RELOC_ELF_PC32 = 1,
    PYTYLIKI_NATIVE_RELOC_ELF_PLT32 = 2,
    PYTYLIKI_NATIVE_RELOC_COFF_REL32 = 3
} pytyliki_native_reloc_v1;

typedef struct pytyliki_native_arena_v1 {
    uint8_t *memory;
    uint32_t capacity;
    uint32_t used;
} pytyliki_native_arena_v1;

typedef struct pytyliki_native_param_v1 {
    uint32_t vreg;
    uint16_t type;
    uint16_t flags;
} pytyliki_native_param_v1;

typedef struct pytyliki_native_inst_v1 {
    uint16_t op;
    uint16_t type;
    uint32_t dst_vreg;
    uint32_t arg_start;
    uint32_t arg_count;
    uint32_t effect_mask;
    uint64_t immediate;
} pytyliki_native_inst_v1;

typedef struct pytyliki_native_block_v1 {
    uint32_t id;
    uint32_t param_start;
    uint32_t param_count;
    uint32_t inst_start;
    uint32_t inst_count;
    uint32_t term_kind;
    uint32_t term_value;
    uint32_t term_is_immediate;
    uint32_t pred_start;
    uint32_t pred_count;
    uint32_t succ_start;
    uint32_t succ_count;
} pytyliki_native_block_v1;

typedef struct pytyliki_native_function_v1 {
    uint32_t id;
    uint32_t block_start;
    uint32_t block_count;
    uint32_t param_start;
    uint32_t param_count;
    uint32_t inst_start;
    uint32_t inst_count;
    uint32_t vreg_count;
    uint32_t frame_size;
    uint32_t abi_kind;
} pytyliki_native_function_v1;

typedef struct pytyliki_native_ir_v1 {
    pytyliki_native_arena_v1 *arena;
    pytyliki_native_ref_v1 functions_ref;
    pytyliki_native_ref_v1 blocks_ref;
    pytyliki_native_ref_v1 params_ref;
    pytyliki_native_ref_v1 insts_ref;
    pytyliki_native_ref_v1 args_ref;
    pytyliki_native_ref_v1 vreg_types_ref;
    uint32_t function_count, block_count, param_count, inst_count, arg_count;
    uint32_t function_capacity, block_capacity, param_capacity, inst_capacity;
    uint32_t arg_capacity, vreg_capacity;
} pytyliki_native_ir_v1;

typedef struct pytyliki_native_buffer_v1 {
    uint8_t *data;
    uint32_t capacity;
    uint32_t size;
} pytyliki_native_buffer_v1;

typedef struct pytyliki_native_options_v1 {
    uint32_t abi_kind;
    uint32_t object_kind;
    uint32_t enable_ibt;
} pytyliki_native_options_v1;

typedef struct pytyliki_native_report_v1 {
    uint32_t struct_size;
    uint32_t status;
    uint32_t function_index;
    uint32_t operation_index;
    uint32_t byte_offset;
    char message[160];
} pytyliki_native_report_v1;

void pytyliki_native_arena_reset_v1(pytyliki_native_arena_v1 *arena);
pytyliki_native_ref_v1 pytyliki_native_arena_alloc_v1(
    pytyliki_native_arena_v1 *arena, uint32_t size, uint32_t alignment);
void *pytyliki_native_arena_resolve_v1(
    pytyliki_native_arena_v1 *arena, pytyliki_native_ref_v1 ref,
    uint32_t size);
pytyliki_native_status_v1 pytyliki_native_ir_init_v1(
    pytyliki_native_ir_v1 *ir, pytyliki_native_arena_v1 *arena);
pytyliki_native_status_v1 pytyliki_native_compile_source_v1(
    const char *source, size_t source_length,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report);

/*
 * Compile one pure Pytyliki main() -> u64 into a static Linux x86_64 ELF64
 * ET_EXEC. The program returns main()'s low eight bits as its process status.
 * The caller owns the arena, output buffer and source bytes.
 */
pytyliki_native_status_v1 pytyliki_native_compile_executable_v1(
    const char *source, size_t source_length,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report);

pytyliki_native_status_v1 pytyliki_native_compile_module_v1(
    const pytyliki_source_module_v1 *module,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report);
pytyliki_native_status_v1 pytyliki_native_apply_relocation_v1(
    uint8_t *code, uint32_t code_length, uint32_t offset,
    uint32_t relocation_type, int64_t symbol_address,
    int64_t place_address, int64_t addend);
const char *pytyliki_native_status_code_v1(pytyliki_native_status_v1 status);

#ifdef __cplusplus
}
#endif
#endif
