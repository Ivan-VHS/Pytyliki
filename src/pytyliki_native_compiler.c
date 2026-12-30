#include "pytyliki_native_compiler.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef struct emitter {
    uint8_t *bytes;
    uint32_t length;
    uint32_t capacity;
    uint32_t failed;
} emitter;

static void set_report(pytyliki_native_report_v1 *report,
                       pytyliki_native_status_v1 status,
                       uint32_t function_index,
                       uint32_t operation_index,
                       const char *message) {
    if (report == NULL) return;
    memset(report, 0, sizeof(*report));
    report->struct_size = (uint32_t)sizeof(*report);
    report->status = (uint32_t)status;
    report->function_index = function_index;
    report->operation_index = operation_index;
    if (message != NULL)
        (void)snprintf(report->message, sizeof(report->message), "%s", message);
}

static uint32_t align_up_u32(uint32_t value, uint32_t alignment) {
    uint32_t mask = alignment - 1u;
    return (value + mask) & ~mask;
}

void pytyliki_native_arena_reset_v1(pytyliki_native_arena_v1 *arena) {
    if (arena != NULL) arena->used = 0u;
}

pytyliki_native_ref_v1 pytyliki_native_arena_alloc_v1(
    pytyliki_native_arena_v1 *arena, uint32_t size, uint32_t alignment) {
    uint32_t start;
    if (arena == NULL || arena->memory == NULL || alignment == 0u ||
        (alignment & (alignment - 1u)) != 0u)
        return PYTYLIKI_NATIVE_REF_NONE;
    if (arena->used > UINT32_MAX - (alignment - 1u))
        return PYTYLIKI_NATIVE_REF_NONE;
    start = align_up_u32(arena->used, alignment);
    if (start > arena->capacity || size > arena->capacity - start)
        return PYTYLIKI_NATIVE_REF_NONE;
    arena->used = start + size;
    memset(arena->memory + start, 0, size);
    return start;
}

void *pytyliki_native_arena_resolve_v1(
    pytyliki_native_arena_v1 *arena, pytyliki_native_ref_v1 ref,
    uint32_t size) {
    if (arena == NULL || arena->memory == NULL ||
        ref == PYTYLIKI_NATIVE_REF_NONE || ref > arena->used ||
        size > arena->used - ref)
        return NULL;
    return arena->memory + ref;
}

pytyliki_native_status_v1 pytyliki_native_ir_init_v1(
    pytyliki_native_ir_v1 *ir, pytyliki_native_arena_v1 *arena) {
    if (ir == NULL || arena == NULL || arena->memory == NULL)
        return PYTYLIKI_NATIVE_INVALID_ARGUMENT;
    memset(ir, 0, sizeof(*ir));
    ir->arena = arena;
    ir->function_capacity = PYTYLIKI_NATIVE_MAX_FUNCTIONS;
    ir->block_capacity = PYTYLIKI_NATIVE_MAX_BLOCKS;
    ir->param_capacity = PYTYLIKI_NATIVE_MAX_PARAMS;
    ir->inst_capacity = PYTYLIKI_NATIVE_MAX_INSTS;
    ir->arg_capacity = PYTYLIKI_NATIVE_MAX_ARGS;
    ir->vreg_capacity = PYTYLIKI_NATIVE_MAX_VREGS;
    ir->functions_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(pytyliki_native_function_v1) * ir->function_capacity),
        (uint32_t)_Alignof(pytyliki_native_function_v1));
    ir->blocks_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(pytyliki_native_block_v1) * ir->block_capacity),
        (uint32_t)_Alignof(pytyliki_native_block_v1));
    ir->params_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(pytyliki_native_param_v1) * ir->param_capacity),
        (uint32_t)_Alignof(pytyliki_native_param_v1));
    ir->insts_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(pytyliki_native_inst_v1) * ir->inst_capacity),
        (uint32_t)_Alignof(pytyliki_native_inst_v1));
    ir->args_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(uint32_t) * ir->arg_capacity),
        (uint32_t)_Alignof(uint32_t));
    ir->vreg_types_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)(sizeof(uint16_t) * ir->vreg_capacity),
        (uint32_t)_Alignof(uint16_t));
    if (ir->functions_ref == PYTYLIKI_NATIVE_REF_NONE ||
        ir->blocks_ref == PYTYLIKI_NATIVE_REF_NONE ||
        ir->params_ref == PYTYLIKI_NATIVE_REF_NONE ||
        ir->insts_ref == PYTYLIKI_NATIVE_REF_NONE ||
        ir->args_ref == PYTYLIKI_NATIVE_REF_NONE ||
        ir->vreg_types_ref == PYTYLIKI_NATIVE_REF_NONE)
        return PYTYLIKI_NATIVE_ARENA_EXHAUSTED;
    return PYTYLIKI_NATIVE_OK;
}

static pytyliki_native_function_v1 *ir_functions(pytyliki_native_ir_v1 *ir) {
    return (pytyliki_native_function_v1 *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->functions_ref,
        (uint32_t)(sizeof(pytyliki_native_function_v1) * ir->function_capacity));
}
static pytyliki_native_block_v1 *ir_blocks(pytyliki_native_ir_v1 *ir) {
    return (pytyliki_native_block_v1 *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->blocks_ref,
        (uint32_t)(sizeof(pytyliki_native_block_v1) * ir->block_capacity));
}
static pytyliki_native_param_v1 *ir_params(pytyliki_native_ir_v1 *ir) {
    return (pytyliki_native_param_v1 *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->params_ref,
        (uint32_t)(sizeof(pytyliki_native_param_v1) * ir->param_capacity));
}
static pytyliki_native_inst_v1 *ir_insts(pytyliki_native_ir_v1 *ir) {
    return (pytyliki_native_inst_v1 *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->insts_ref,
        (uint32_t)(sizeof(pytyliki_native_inst_v1) * ir->inst_capacity));
}
static uint32_t *ir_args(pytyliki_native_ir_v1 *ir) {
    return (uint32_t *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->args_ref,
        (uint32_t)(sizeof(uint32_t) * ir->arg_capacity));
}
static uint16_t *ir_vreg_types(pytyliki_native_ir_v1 *ir) {
    return (uint16_t *)pytyliki_native_arena_resolve_v1(
        ir->arena, ir->vreg_types_ref,
        (uint32_t)(sizeof(uint16_t) * ir->vreg_capacity));
}

static pytyliki_native_status_v1 fail_ir(pytyliki_native_report_v1 *report,
                                         pytyliki_native_status_v1 status,
                                         const char *message,
                                         uint32_t operation_index) {
    set_report(report, status, 0u, operation_index, message);
    return status;
}

static uint16_t map_source_type(uint32_t source_type) {
    switch ((pytyliki_source_type_v1)source_type) {
        case PYTYLIKI_TYPE_BOOL: return PYTYLIKI_NATIVE_TYPE_BOOL;
        case PYTYLIKI_TYPE_U32: return PYTYLIKI_NATIVE_TYPE_U32;
        case PYTYLIKI_TYPE_U64:
        case PYTYLIKI_TYPE_USIZE: return PYTYLIKI_NATIVE_TYPE_U64;
        default: return PYTYLIKI_NATIVE_TYPE_INVALID;
    }
}

static int source_scalar_type(uint32_t source_type) {
    return map_source_type(source_type) != PYTYLIKI_NATIVE_TYPE_INVALID;
}

static int find_source_vreg(const pytyliki_source_function_v1 *function,
                            const uint32_t *parameter_vregs,
                            const uint32_t *local_vregs,
                            const char *name, uint32_t *out_vreg) {
    uint32_t i;
    for (i = 0u; i < function->parameter_count; ++i) {
        if (strcmp(function->parameters[i].name, name) == 0) {
            *out_vreg = parameter_vregs[i];
            return 1;
        }
    }
    for (i = 0u; i < function->local_count; ++i) {
        if (local_vregs[i] != PYTYLIKI_NATIVE_REF_NONE &&
            strcmp(function->locals[i].name, name) == 0) {
            *out_vreg = local_vregs[i];
            return 1;
        }
    }
    return 0;
}

static pytyliki_native_status_v1 add_ir_inst(
    pytyliki_native_ir_v1 *ir, pytyliki_native_function_v1 *fn,
    pytyliki_native_block_v1 *block, uint16_t op, uint16_t type,
    const uint32_t *args, uint32_t arg_count, uint64_t immediate,
    uint32_t *out_vreg) {
    pytyliki_native_inst_v1 *insts = ir_insts(ir);
    uint32_t *arg_pool = ir_args(ir);
    uint16_t *types = ir_vreg_types(ir);
    pytyliki_native_inst_v1 *inst;
    uint32_t dst;
    if (ir->inst_count >= ir->inst_capacity ||
        ir->arg_count > ir->arg_capacity ||
        arg_count > ir->arg_capacity - ir->arg_count ||
        fn->vreg_count >= ir->vreg_capacity)
        return PYTYLIKI_NATIVE_LIMIT_EXCEEDED;
    dst = fn->vreg_count++;
    inst = &insts[ir->inst_count];
    inst->op = op;
    inst->type = type;
    inst->dst_vreg = dst;
    inst->arg_start = ir->arg_count;
    inst->arg_count = arg_count;
    inst->effect_mask = 0u;
    inst->immediate = immediate;
    if (arg_count != 0u)
        memcpy(&arg_pool[ir->arg_count], args, sizeof(uint32_t) * arg_count);
    ir->arg_count += arg_count;
    ++ir->inst_count;
    ++fn->inst_count;
    ++block->inst_count;
    types[dst] = type;
    *out_vreg = dst;
    return PYTYLIKI_NATIVE_OK;
}

static pytyliki_native_status_v1 source_value_to_vreg(
    const pytyliki_source_function_v1 *source_fn,
    const pytyliki_source_value_v1 *value,
    const uint32_t *parameter_vregs, const uint32_t *local_vregs,
    pytyliki_native_ir_v1 *ir, pytyliki_native_function_v1 *fn,
    pytyliki_native_block_v1 *block, uint32_t *out_vreg) {
    if (value->kind == PYTYLIKI_VALUE_VARIABLE) {
        if (!find_source_vreg(source_fn, parameter_vregs, local_vregs,
                              value->text, out_vreg))
            return PYTYLIKI_NATIVE_IR_INVALID;
        return PYTYLIKI_NATIVE_OK;
    }
    if (value->kind == PYTYLIKI_VALUE_INTEGER) {
        uint16_t type = map_source_type(value->type);
        if (type == PYTYLIKI_NATIVE_TYPE_INVALID) type = PYTYLIKI_NATIVE_TYPE_U64;
        return add_ir_inst(ir, fn, block, PYTYLIKI_NATIVE_IR_CONST_U64,
                           type, NULL, 0u, value->integer, out_vreg);
    }
    return PYTYLIKI_NATIVE_UNSUPPORTED;
}

static pytyliki_native_status_v1 lower_source_module(
    const pytyliki_source_module_v1 *module,
    uint32_t abi_kind,
    pytyliki_native_ir_v1 *ir,
    pytyliki_native_report_v1 *report,
    char function_name[PYTYLIKI_SOURCE_NAME_CAP]) {
    pytyliki_native_function_v1 *functions = ir_functions(ir);
    pytyliki_native_block_v1 *blocks = ir_blocks(ir);
    pytyliki_native_param_v1 *params = ir_params(ir);
    uint16_t *types = ir_vreg_types(ir);
    const pytyliki_source_function_v1 *src;
    pytyliki_native_function_v1 *fn;
    pytyliki_native_block_v1 *block;
    uint32_t parameter_vregs[PYTYLIKI_SOURCE_MAX_PARAMETERS];
    uint32_t local_vregs[PYTYLIKI_SOURCE_MAX_LOCALS];
    uint32_t i, term_value = PYTYLIKI_NATIVE_REF_NONE;
    uint32_t max_parameters = abi_kind == PYTYLIKI_NATIVE_ABI_SYSV_AMD64 ? 6u : 4u;
    pytyliki_native_status_v1 status;

    if (module->abi_version != PYTYLIKI_SOURCE_ABI_V1 ||
        module->function_count != 1u || strcmp(module->target, "x86_64") != 0)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "native v1 accepts one x86_64 source function per object", 0u);
    src = &module->functions[0];
    if (src->is_comptime != 0u || src->effects != 0u ||
        !source_scalar_type(src->return_type) ||
        src->parameter_count > max_parameters)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "only pure scalar functions with ABI-register parameters are supported", 0u);
    if (src->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
        src->local_count > PYTYLIKI_SOURCE_MAX_LOCALS)
        return fail_ir(report, PYTYLIKI_NATIVE_LIMIT_EXCEEDED,
                       "source function exceeds bounded parameter/local limits", 0u);

    fn = &functions[0];
    memset(fn, 0, sizeof(*fn));
    fn->id = 0u;
    fn->block_start = 0u;
    fn->block_count = 1u;
    fn->param_start = 0u;
    fn->param_count = src->parameter_count;
    fn->inst_start = 0u;
    fn->abi_kind = abi_kind;
    memset(&blocks[0], 0, sizeof(blocks[0]));
    block = &blocks[0];
    block->id = 0u;
    block->param_start = 0u;
    block->param_count = src->parameter_count;
    block->inst_start = 0u;
    ir->function_count = 1u;
    ir->block_count = 1u;
    ir->param_count = src->parameter_count;
    for (i = 0u; i < PYTYLIKI_SOURCE_MAX_LOCALS; ++i)
        local_vregs[i] = PYTYLIKI_NATIVE_REF_NONE;

    for (i = 0u; i < src->parameter_count; ++i) {
        uint16_t type = map_source_type(src->parameters[i].type);
        if (type == PYTYLIKI_NATIVE_TYPE_INVALID ||
            ir->param_count > ir->param_capacity || i >= ir->vreg_capacity)
            return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                           "parameter type is not a supported scalar ABI type", 0u);
        parameter_vregs[i] = i;
        params[i].vreg = i;
        params[i].type = type;
        params[i].flags = 0u;
        types[i] = type;
        ++fn->vreg_count;
    }

    for (i = 0u; i < src->operation_count; ++i) {
        const pytyliki_source_operation_v1 *op = &src->operations[i];
        if (op->statement_kind == PYTYLIKI_STATEMENT_BIND) {
            uint32_t args[2], dst, local_index;
            if ((op->intrinsic_id != PYTYLIKI_INTRINSIC_BITS_ROTATE_LEFT_U64 &&
                 op->intrinsic_id != PYTYLIKI_INTRINSIC_ADD_WRAP_U64 &&
                 op->intrinsic_id != PYTYLIKI_INTRINSIC_ADD_SAT_U64) ||
                op->argument_count != 2u || op->result_type != PYTYLIKI_TYPE_U64)
                return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                               "v1 binding supports bits.rotate_left_u64, add.wrap and add.sat", i);
            for (local_index = 0u; local_index < src->local_count; ++local_index)
                if (strcmp(src->locals[local_index].name, op->binding_name) == 0) break;
            if (local_index == src->local_count)
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "binding does not match a declared local", i);
            status = source_value_to_vreg(src, &op->arguments[0], parameter_vregs,
                                          local_vregs, ir, fn, block, &args[0]);
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "unsupported first rotate operand", i);
            status = source_value_to_vreg(src, &op->arguments[1], parameter_vregs,
                                          local_vregs, ir, fn, block, &args[1]);
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "unsupported second rotate operand", i);
            {
                uint16_t native_op = PYTYLIKI_NATIVE_IR_ROL_U64;
                if (op->intrinsic_id == PYTYLIKI_INTRINSIC_ADD_WRAP_U64)
                    native_op = PYTYLIKI_NATIVE_IR_ADD_WRAP_U64;
                else if (op->intrinsic_id == PYTYLIKI_INTRINSIC_ADD_SAT_U64)
                    native_op = PYTYLIKI_NATIVE_IR_ADD_SAT_U64;
                status = add_ir_inst(ir, fn, block, native_op,
                                     PYTYLIKI_NATIVE_TYPE_U64, args, 2u, 0u, &dst);
            }
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "IR instruction capacity exhausted", i);
            local_vregs[local_index] = dst;
        } else if (op->statement_kind == PYTYLIKI_STATEMENT_RETURN_VALUE) {
            if (op->argument_count != 1u ||
                !find_source_vreg(src, parameter_vregs, local_vregs,
                                  op->arguments[0].text, &term_value))
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "return references an unknown or unlowered value", i);
            block->term_kind = PYTYLIKI_NATIVE_TERM_RET;
            block->term_value = term_value;
            block->term_is_immediate = 0u;
        } else if (op->statement_kind == PYTYLIKI_STATEMENT_RETURN_CALL) {
            uint32_t args[2];
            if ((op->intrinsic_id != PYTYLIKI_INTRINSIC_BITS_ROTATE_LEFT_U64 &&
                 op->intrinsic_id != PYTYLIKI_INTRINSIC_ADD_WRAP_U64 &&
                 op->intrinsic_id != PYTYLIKI_INTRINSIC_ADD_SAT_U64) ||
                op->argument_count != 2u || src->return_type != PYTYLIKI_TYPE_U64)
                return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                               "return-call lowering supports rotate, add.wrap and add.sat", i);
            status = source_value_to_vreg(src, &op->arguments[0], parameter_vregs,
                                          local_vregs, ir, fn, block, &args[0]);
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "unsupported first rotate operand", i);
            status = source_value_to_vreg(src, &op->arguments[1], parameter_vregs,
                                          local_vregs, ir, fn, block, &args[1]);
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "unsupported second rotate operand", i);
            {
                uint16_t native_op = PYTYLIKI_NATIVE_IR_ROL_U64;
                if (op->intrinsic_id == PYTYLIKI_INTRINSIC_ADD_WRAP_U64)
                    native_op = PYTYLIKI_NATIVE_IR_ADD_WRAP_U64;
                else if (op->intrinsic_id == PYTYLIKI_INTRINSIC_ADD_SAT_U64)
                    native_op = PYTYLIKI_NATIVE_IR_ADD_SAT_U64;
                status = add_ir_inst(ir, fn, block, native_op,
                                     PYTYLIKI_NATIVE_TYPE_U64, args, 2u, 0u, &term_value);
            }
            if (status != PYTYLIKI_NATIVE_OK)
                return fail_ir(report, status, "IR instruction capacity exhausted", i);
            block->term_kind = PYTYLIKI_NATIVE_TERM_RET;
            block->term_value = term_value;
            block->term_is_immediate = 0u;
        } else {
            return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                           "side-effecting and unit statements are not lowered in v1", i);
        }
    }
    if (block->term_kind != PYTYLIKI_NATIVE_TERM_RET)
        return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                       "source function has no supported return terminator", src->operation_count);
    fn->inst_count = ir->inst_count;
    fn->frame_size = align_up_u32(fn->vreg_count * 8u, 16u);
    (void)snprintf(function_name, PYTYLIKI_SOURCE_NAME_CAP, "%s", src->name);
    return PYTYLIKI_NATIVE_OK;
}

static void emit_byte(emitter *out, uint8_t value) {
    if (out->length >= out->capacity) { out->failed = 1u; return; }
    out->bytes[out->length++] = value;
}
static void emit_u32(emitter *out, uint32_t value) {
    emit_byte(out, (uint8_t)value);
    emit_byte(out, (uint8_t)(value >> 8));
    emit_byte(out, (uint8_t)(value >> 16));
    emit_byte(out, (uint8_t)(value >> 24));
}
static void emit_u64(emitter *out, uint64_t value) {
    emit_u32(out, (uint32_t)value);
    emit_u32(out, (uint32_t)(value >> 32));
}
static int32_t stack_displacement(uint32_t vreg) {
    return -(int32_t)((vreg + 1u) * 8u);
}
static void emit_store_reg64(emitter *out, uint8_t reg, uint32_t vreg) {
    uint8_t rex = (uint8_t)(0x48u | (reg >= 8u ? 0x04u : 0u));
    emit_byte(out, rex); emit_byte(out, 0x89u);
    emit_byte(out, (uint8_t)(0x85u | ((reg & 7u) << 3)));
    emit_u32(out, (uint32_t)stack_displacement(vreg));
}
static void emit_load_reg64(emitter *out, uint8_t reg, uint32_t vreg) {
    uint8_t rex = (uint8_t)(0x48u | (reg >= 8u ? 0x04u : 0u));
    emit_byte(out, rex); emit_byte(out, 0x8Bu);
    emit_byte(out, (uint8_t)(0x85u | ((reg & 7u) << 3)));
    emit_u32(out, (uint32_t)stack_displacement(vreg));
}
static void emit_move_eax_from_reg32(emitter *out, uint8_t reg) {
    if (reg >= 8u) emit_byte(out, 0x44u);
    emit_byte(out, 0x89u);
    emit_byte(out, (uint8_t)(0xC0u | ((reg & 7u) << 3)));
}
static void emit_sub_rsp(emitter *out, uint32_t frame_size) {
    if (frame_size == 0u) return;
    if (frame_size <= 127u) {
        emit_byte(out, 0x48u); emit_byte(out, 0x83u); emit_byte(out, 0xECu);
        emit_byte(out, (uint8_t)frame_size);
    } else {
        emit_byte(out, 0x48u); emit_byte(out, 0x81u); emit_byte(out, 0xECu);
        emit_u32(out, frame_size);
    }
}
static uint8_t sysv_argument_register(uint32_t index) {
    static const uint8_t regs[6] = {7u, 6u, 2u, 1u, 8u, 9u};
    return regs[index];
}
static uint8_t win64_argument_register(uint32_t index) {
    static const uint8_t regs[4] = {1u, 2u, 8u, 9u};
    return regs[index];
}

static pytyliki_native_status_v1 verify_ir(pytyliki_native_ir_v1 *ir,
                                            pytyliki_native_report_v1 *report) {
    pytyliki_native_function_v1 *functions = ir_functions(ir);
    pytyliki_native_block_v1 *blocks = ir_blocks(ir);
    pytyliki_native_param_v1 *params = ir_params(ir);
    pytyliki_native_inst_v1 *insts = ir_insts(ir);
    uint32_t *args = ir_args(ir);
    uint16_t *types = ir_vreg_types(ir);
    uint8_t defined[PYTYLIKI_NATIVE_MAX_VREGS] = {0};
    uint32_t i, j;
    if (ir->function_count != 1u || ir->block_count != 1u)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "v1 encoder accepts one function and one basic block", 0u);
    if (functions[0].block_start != 0u || functions[0].block_count != 1u ||
        functions[0].param_start > ir->param_count ||
        functions[0].param_count > ir->param_count - functions[0].param_start ||
        functions[0].inst_start > ir->inst_count ||
        functions[0].inst_count > ir->inst_count - functions[0].inst_start ||
        functions[0].vreg_count > PYTYLIKI_NATIVE_MAX_VREGS ||
        blocks[0].param_start > ir->param_count ||
        blocks[0].param_count > ir->param_count - blocks[0].param_start ||
        blocks[0].inst_start > ir->inst_count ||
        blocks[0].inst_count > ir->inst_count - blocks[0].inst_start)
        return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                       "function range or SSA value count is invalid", 0u);
    if (blocks[0].term_kind != PYTYLIKI_NATIVE_TERM_RET)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "only return terminators are currently encoded", 0u);
    for (i = 0u; i < blocks[0].param_count; ++i) {
        uint32_t vreg = params[blocks[0].param_start + i].vreg;
        if (vreg >= functions[0].vreg_count || defined[vreg] ||
            params[blocks[0].param_start + i].type != types[vreg] ||
            (types[vreg] != PYTYLIKI_NATIVE_TYPE_BOOL &&
             types[vreg] != PYTYLIKI_NATIVE_TYPE_U32 &&
             types[vreg] != PYTYLIKI_NATIVE_TYPE_U64))
            return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                           "block parameter has an invalid id or scalar type", 0u);
        defined[vreg] = 1u;
    }
    for (i = 0u; i < blocks[0].inst_count; ++i) {
        pytyliki_native_inst_v1 *inst = &insts[blocks[0].inst_start + i];
        if (inst->dst_vreg >= functions[0].vreg_count || defined[inst->dst_vreg] ||
            inst->arg_start > ir->arg_count || inst->arg_count > ir->arg_count - inst->arg_start)
            return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                           "instruction destination or operand range is invalid", i);
        if ((inst->op == PYTYLIKI_NATIVE_IR_CONST_U64 && inst->arg_count != 0u) ||
            (inst->op == PYTYLIKI_NATIVE_IR_ADD_WRAP_U64 && inst->arg_count != 2u) ||
            (inst->op == PYTYLIKI_NATIVE_IR_ROL_U64 && inst->arg_count != 2u) ||
            (inst->op == PYTYLIKI_NATIVE_IR_ADD_SAT_U64 && inst->arg_count != 2u) ||
            (inst->op != PYTYLIKI_NATIVE_IR_CONST_U64 &&
             inst->op != PYTYLIKI_NATIVE_IR_ADD_WRAP_U64 &&
             inst->op != PYTYLIKI_NATIVE_IR_ROL_U64 &&
             inst->op != PYTYLIKI_NATIVE_IR_ADD_SAT_U64) || inst->effect_mask != 0u)
            return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                           "instruction opcode, arity or effect is not supported", i);
        for (j = 0u; j < inst->arg_count; ++j) {
            uint32_t operand = args[inst->arg_start + j];
            if (operand >= functions[0].vreg_count || !defined[operand])
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "SSA operand is used before its definition", i);
        }
        if (inst->type != types[inst->dst_vreg])
            return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                           "instruction result type disagrees with its SSA destination", i);
        if (inst->op == PYTYLIKI_NATIVE_IR_CONST_U64) {
            if (inst->type != PYTYLIKI_NATIVE_TYPE_U64 &&
                inst->type != PYTYLIKI_NATIVE_TYPE_U32 &&
                inst->type != PYTYLIKI_NATIVE_TYPE_BOOL)
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "constant has an unsupported scalar type", i);
        } else if (inst->op == PYTYLIKI_NATIVE_IR_ROL_U64) {
            if (inst->type != PYTYLIKI_NATIVE_TYPE_U64 ||
                types[args[inst->arg_start]] != PYTYLIKI_NATIVE_TYPE_U64 ||
                types[args[inst->arg_start + 1u]] != PYTYLIKI_NATIVE_TYPE_U32)
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "rotate requires u64 value and u32 count", i);
        } else if (inst->op == PYTYLIKI_NATIVE_IR_ADD_WRAP_U64 ||
                   inst->op == PYTYLIKI_NATIVE_IR_ADD_SAT_U64) {
            if (inst->type != PYTYLIKI_NATIVE_TYPE_U64 ||
                types[args[inst->arg_start]] != PYTYLIKI_NATIVE_TYPE_U64 ||
                types[args[inst->arg_start + 1u]] != PYTYLIKI_NATIVE_TYPE_U64)
                return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                               "64-bit addition requires two u64 operands", i);
        }
        defined[inst->dst_vreg] = 1u;
    }
    if (blocks[0].term_is_immediate == 0u &&
        (blocks[0].term_value >= functions[0].vreg_count ||
         !defined[blocks[0].term_value]))
        return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                       "return operand is not a defined SSA value", blocks[0].inst_count);
    if (functions[0].frame_size < functions[0].vreg_count * 8u ||
        (functions[0].frame_size & 15u) != 0u)
        return fail_ir(report, PYTYLIKI_NATIVE_IR_INVALID,
                       "stack frame is too small or not 16-byte aligned", 0u);
    return PYTYLIKI_NATIVE_OK;
}

static pytyliki_native_status_v1 emit_function(
    pytyliki_native_ir_v1 *ir, const pytyliki_native_options_v1 *options,
    uint8_t *code, uint32_t code_capacity, uint32_t *code_size,
    pytyliki_native_report_v1 *report) {
    pytyliki_native_function_v1 *fn = ir_functions(ir);
    pytyliki_native_block_v1 *block = ir_blocks(ir);
    pytyliki_native_param_v1 *params = ir_params(ir);
    pytyliki_native_inst_v1 *insts = ir_insts(ir);
    uint32_t *args = ir_args(ir);
    uint16_t *types = ir_vreg_types(ir);
    emitter out;
    uint32_t i;
    pytyliki_native_status_v1 status = verify_ir(ir, report);
    if (status != PYTYLIKI_NATIVE_OK) return status;
    out.bytes = code; out.length = 0u; out.capacity = code_capacity; out.failed = 0u;
    if (options->enable_ibt) {
        emit_byte(&out, 0xF3u); emit_byte(&out, 0x0Fu);
        emit_byte(&out, 0x1Eu); emit_byte(&out, 0xFAu);
    }
    emit_byte(&out, 0x55u);                 /* push rbp */
    emit_byte(&out, 0x48u); emit_byte(&out, 0x89u); emit_byte(&out, 0xE5u);
    emit_sub_rsp(&out, fn[0].frame_size);
    for (i = 0u; i < fn[0].param_count; ++i) {
        uint8_t reg = fn[0].abi_kind == PYTYLIKI_NATIVE_ABI_SYSV_AMD64
            ? sysv_argument_register(i) : win64_argument_register(i);
        uint32_t vreg = params[fn[0].param_start + i].vreg;
        if (types[vreg] == PYTYLIKI_NATIVE_TYPE_U32 ||
            types[vreg] == PYTYLIKI_NATIVE_TYPE_BOOL) {
            emit_move_eax_from_reg32(&out, reg);
            emit_store_reg64(&out, 0u, vreg);
        } else {
            emit_store_reg64(&out, reg, vreg);
        }
    }
    for (i = 0u; i < block[0].inst_count; ++i) {
        pytyliki_native_inst_v1 *inst = &insts[block[0].inst_start + i];
        if (inst->op == PYTYLIKI_NATIVE_IR_CONST_U64) {
            emit_byte(&out, 0x48u); emit_byte(&out, 0xB8u);
            emit_u64(&out, inst->immediate);
            emit_store_reg64(&out, 0u, inst->dst_vreg);
        } else if (inst->op == PYTYLIKI_NATIVE_IR_ADD_WRAP_U64) {
            emit_load_reg64(&out, 0u, args[inst->arg_start]);
            emit_byte(&out, 0x48u); emit_byte(&out, 0x03u); emit_byte(&out, 0x85u);
            emit_u32(&out, (uint32_t)stack_displacement(args[inst->arg_start + 1u]));
            emit_store_reg64(&out, 0u, inst->dst_vreg);
        } else if (inst->op == PYTYLIKI_NATIVE_IR_ROL_U64) {
            emit_load_reg64(&out, 0u, args[inst->arg_start]);
            emit_byte(&out, 0x8Bu); emit_byte(&out, 0x8Du);
            emit_u32(&out, (uint32_t)stack_displacement(args[inst->arg_start + 1u]));
            emit_byte(&out, 0x48u); emit_byte(&out, 0xD3u); emit_byte(&out, 0xC0u);
            emit_store_reg64(&out, 0u, inst->dst_vreg);
        } else if (inst->op == PYTYLIKI_NATIVE_IR_ADD_SAT_U64) {
            emit_load_reg64(&out, 0u, args[inst->arg_start]);
            emit_byte(&out, 0x48u); emit_byte(&out, 0x03u); emit_byte(&out, 0x85u);
            emit_u32(&out, (uint32_t)stack_displacement(args[inst->arg_start + 1u]));
            emit_byte(&out, 0x4Du); emit_byte(&out, 0x19u); emit_byte(&out, 0xD2u);
            emit_byte(&out, 0x4Cu); emit_byte(&out, 0x09u); emit_byte(&out, 0xD0u);
            emit_store_reg64(&out, 0u, inst->dst_vreg);
        }
    }
    if (block[0].term_is_immediate != 0u) {
        emit_byte(&out, 0x48u); emit_byte(&out, 0xB8u);
        emit_u64(&out, block[0].term_value);
    } else {
        emit_load_reg64(&out, 0u, block[0].term_value);
    }
    emit_byte(&out, 0xC9u); emit_byte(&out, 0xC3u);
    if (out.failed) return fail_ir(report, PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL,
                                   "machine-code buffer is too small", block[0].inst_count);
    *code_size = out.length;
    return PYTYLIKI_NATIVE_OK;
}

static void write_u16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
}
static void write_u32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}
static void write_u64(uint8_t *p, uint64_t v) {
    write_u32(p, (uint32_t)v); write_u32(p + 4, (uint32_t)(v >> 32));
}
static uint32_t find_string_offset(const char *table, uint32_t table_size,
                                   const char *needle) {
    uint32_t i;
    uint32_t needle_size = (uint32_t)strlen(needle);
    for (i = 0u; i + needle_size < table_size; ++i)
        if (memcmp(table + i, needle, needle_size) == 0 &&
            table[i + needle_size] == '\0')
            return i;
    return 0u;
}
static void write_elf_section(uint8_t *p, uint32_t name, uint32_t type,
                              uint64_t flags, uint64_t offset, uint64_t size,
                              uint32_t link, uint32_t info,
                              uint64_t align, uint64_t entsize) {
    write_u32(p, name); write_u32(p + 4, type); write_u64(p + 8, flags);
    write_u64(p + 16, 0u); write_u64(p + 24, offset); write_u64(p + 32, size);
    write_u32(p + 40, link); write_u32(p + 44, info);
    write_u64(p + 48, align); write_u64(p + 56, entsize);
}

static pytyliki_native_status_v1 write_elf64(
    const uint8_t *code, uint32_t code_size, const char *function_name,
    uint32_t enable_ibt, pytyliki_native_buffer_v1 *output) {
    static const char section_names[] =
        "\0.text\0.note.GNU-stack\0.symtab\0.strtab\0.shstrtab\0.note.gnu.property\0";
    uint8_t *p = output->data;
    uint32_t text_off, stack_off, sym_off, str_off, shstr_off, prop_off = 0u;
    uint32_t shoff, section_count = enable_ibt ? 7u : 6u, file_size;
    uint32_t name_len = (uint32_t)strlen(function_name);
    uint32_t str_size = name_len + 2u;
    uint32_t sym_size = 48u;
    uint32_t shstr_size = (uint32_t)sizeof(section_names);
    uint32_t shstrndx = 5u;
    uint32_t property_size = 32u;
    if (p == NULL || output->capacity < 64u) return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
    memset(p, 0, output->capacity);
    text_off = 64u;
    if (text_off > output->capacity || code_size > output->capacity - text_off)
        return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
    memcpy(p + text_off, code, code_size);
    stack_off = text_off + code_size;
    sym_off = align_up_u32(stack_off, 8u);
    str_off = sym_off + sym_size;
    shstr_off = str_off + str_size;
    if (shstr_off > output->capacity || shstr_size > output->capacity - shstr_off)
        return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
    write_u32(p + sym_off + 24u, 1u);
    p[sym_off + 28u] = 0x12u;
    write_u16(p + sym_off + 30u, 1u);
    write_u64(p + sym_off + 40u, code_size);
    p[str_off] = 0u;
    memcpy(p + str_off + 1u, function_name, name_len);
    p[str_off + 1u + name_len] = 0u;
    memcpy(p + shstr_off, section_names, shstr_size);
    if (enable_ibt) {
        prop_off = align_up_u32(shstr_off + shstr_size, 8u);
        if (prop_off > output->capacity || property_size > output->capacity - prop_off)
            return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
        write_u32(p + prop_off, 4u); write_u32(p + prop_off + 4u, 16u);
        write_u32(p + prop_off + 8u, 5u);
        memcpy(p + prop_off + 12u, "GNU\0", 4u);
        write_u32(p + prop_off + 16u, UINT32_C(0xC0000002));
        write_u32(p + prop_off + 20u, 4u);
        write_u32(p + prop_off + 24u, 1u);
    }
    shoff = align_up_u32(enable_ibt ? prop_off + property_size : shstr_off + shstr_size, 8u);
    if (shoff > output->capacity || section_count * 64u > output->capacity - shoff)
        return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
    p[0]=0x7Fu; p[1]='E'; p[2]='L'; p[3]='F'; p[4]=2u; p[5]=1u; p[6]=1u;
    write_u16(p + 16u, 1u); write_u16(p + 18u, 62u); write_u32(p + 20u, 1u);
    write_u64(p + 40u, shoff); write_u16(p + 52u, 64u);
    write_u16(p + 58u, 64u); write_u16(p + 60u, (uint16_t)section_count);
    write_u16(p + 62u, (uint16_t)shstrndx);
    write_elf_section(p + shoff, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    write_elf_section(p + shoff + 64u, find_string_offset(section_names, shstr_size, ".text"),
                      1u, 6u, text_off, code_size, 0u, 0u, 16u, 0u);
    write_elf_section(p + shoff + 128u, find_string_offset(section_names, shstr_size, ".note.GNU-stack"),
                      1u, 0u, stack_off, 0u, 0u, 0u, 1u, 0u);
    write_elf_section(p + shoff + 192u, find_string_offset(section_names, shstr_size, ".symtab"),
                      2u, 0u, sym_off, sym_size, 4u, 1u, 8u, 24u);
    write_elf_section(p + shoff + 256u, find_string_offset(section_names, shstr_size, ".strtab"),
                      3u, 0u, str_off, str_size, 0u, 0u, 1u, 0u);
    write_elf_section(p + shoff + 320u, find_string_offset(section_names, shstr_size, ".shstrtab"),
                      3u, 0u, shstr_off, shstr_size, 0u, 0u, 1u, 0u);
    if (enable_ibt)
        write_elf_section(p + shoff + 384u, find_string_offset(section_names, shstr_size, ".note.gnu.property"),
                          7u, 2u, prop_off, property_size, 0u, 0u, 8u, 0u);
    file_size = shoff + section_count * 64u;
    output->size = file_size;
    return PYTYLIKI_NATIVE_OK;
}

static pytyliki_native_status_v1 write_coff64(
    const uint8_t *code, uint32_t code_size, const char *function_name,
    pytyliki_native_buffer_v1 *output) {
    uint32_t name_len = (uint32_t)strlen(function_name);
    uint32_t raw_off = 60u;
    uint32_t sym_off = align_up_u32(raw_off + code_size, 4u);
    uint32_t string_size = name_len + 5u;
    uint32_t total = sym_off + 18u + string_size;
    uint8_t *p = output->data;
    if (p == NULL || total > output->capacity)
        return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;
    memset(p, 0, total);
    write_u16(p, 0x8664u); write_u16(p + 2u, 1u);
    write_u32(p + 8u, sym_off); write_u32(p + 12u, 1u);
    memcpy(p + 20u, ".text", 5u);
    write_u32(p + 20u + 16u, code_size);
    write_u32(p + 20u + 20u, raw_off);
    write_u32(p + 20u + 36u, UINT32_C(0x60500020));
    memcpy(p + raw_off, code, code_size);
    write_u32(p + sym_off + 4u, 4u);
    write_u16(p + sym_off + 12u, 1u);
    write_u16(p + sym_off + 14u, 0x20u);
    p[sym_off + 16u] = 2u;
    write_u32(p + sym_off + 18u, string_size);
    memcpy(p + sym_off + 22u, function_name, name_len);
    p[sym_off + 22u + name_len] = 0u;
    output->size = total;
    return PYTYLIKI_NATIVE_OK;
}

pytyliki_native_status_v1 pytyliki_native_apply_relocation_v1(
    uint8_t *code, uint32_t code_length, uint32_t offset,
    uint32_t relocation_type, int64_t symbol_address,
    int64_t place_address, int64_t addend) {
    int64_t value;
    int32_t narrowed;
    if (code == NULL || offset > code_length || 4u > code_length - offset)
        return PYTYLIKI_NATIVE_INVALID_ARGUMENT;
    if ((addend > 0 && symbol_address > INT64_MAX - addend) ||
        (addend < 0 && symbol_address < INT64_MIN - addend))
        return PYTYLIKI_NATIVE_RELOCATION_RANGE;
    value = symbol_address + addend;
    if (relocation_type == PYTYLIKI_NATIVE_RELOC_COFF_REL32) {
        if (place_address > INT64_MAX - 4)
            return PYTYLIKI_NATIVE_RELOCATION_RANGE;
        place_address += 4;
    } else if (relocation_type != PYTYLIKI_NATIVE_RELOC_ELF_PC32 &&
               relocation_type != PYTYLIKI_NATIVE_RELOC_ELF_PLT32) {
        return PYTYLIKI_NATIVE_UNSUPPORTED;
    }
    if ((place_address > 0 && value < INT64_MIN + place_address) ||
        (place_address < 0 && value > INT64_MAX + place_address))
        return PYTYLIKI_NATIVE_RELOCATION_RANGE;
    value -= place_address;
    if (value < INT32_MIN || value > INT32_MAX)
        return PYTYLIKI_NATIVE_RELOCATION_RANGE;
    narrowed = (int32_t)value;
    write_u32(code + offset, (uint32_t)narrowed);
    return PYTYLIKI_NATIVE_OK;
}

static pytyliki_native_status_v1 compile_module_internal(
    const pytyliki_source_module_v1 *module,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report,
    int reset_arena);

pytyliki_native_status_v1 pytyliki_native_compile_source_v1(
    const char *source, size_t source_length,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report) {
    pytyliki_source_module_v1 *module;
    pytyliki_source_report_v1 source_report;
    pytyliki_native_ref_v1 module_ref;
    int source_status;
    if (output != NULL) output->size = 0u;
    if (report != NULL) memset(report, 0, sizeof(*report));
    if (source == NULL || source_length == 0u || options == NULL ||
        arena == NULL || output == NULL || arena->memory == NULL)
        return fail_ir(report, PYTYLIKI_NATIVE_INVALID_ARGUMENT,
                       "source compiler requires non-empty source and valid outputs", 0u);
    pytyliki_native_arena_reset_v1(arena);
    module_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)sizeof(*module),
        (uint32_t)_Alignof(pytyliki_source_module_v1));
    if (module_ref == PYTYLIKI_NATIVE_REF_NONE)
        return fail_ir(report, PYTYLIKI_NATIVE_ARENA_EXHAUSTED,
                       "arena must hold the bounded source module before IR storage", 0u);
    module = (pytyliki_source_module_v1 *)pytyliki_native_arena_resolve_v1(
        arena, module_ref, (uint32_t)sizeof(*module));
    memset(&source_report, 0, sizeof(source_report));
    source_status = pytyliki_source_parse_v1(source, source_length,
                                             module, &source_report);
    if (source_status != 0) {
        set_report(report, PYTYLIKI_NATIVE_SOURCE_INVALID,
                   source_report.function_index, source_report.operation_index,
                   source_report.message[0] == '\0'
                       ? "Pytyliki source frontend rejected the module"
                       : source_report.message);
        return PYTYLIKI_NATIVE_SOURCE_INVALID;
    }
    return compile_module_internal(
        module, options, arena, output, report, 0);
}

static pytyliki_native_status_v1 compile_module_internal(
    const pytyliki_source_module_v1 *module,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report,
    int reset_arena) {
    pytyliki_native_ir_v1 ir;
    pytyliki_native_status_v1 status;
    uint8_t code[PYTYLIKI_NATIVE_MAX_CODE];
    uint32_t code_size = 0u;
    char function_name[PYTYLIKI_SOURCE_NAME_CAP] = {0};
    if (report != NULL) memset(report, 0, sizeof(*report));
    if (output != NULL) output->size = 0u;
    if (module == NULL || options == NULL || arena == NULL || output == NULL ||
        output->data == NULL || arena->memory == NULL ||
        (options->abi_kind != PYTYLIKI_NATIVE_ABI_SYSV_AMD64 &&
         options->abi_kind != PYTYLIKI_NATIVE_ABI_WIN64) ||
        options->object_kind > PYTYLIKI_NATIVE_OBJECT_COFF64)
        return fail_ir(report, PYTYLIKI_NATIVE_INVALID_ARGUMENT,
                       "invalid compiler input or target selection", 0u);
    if (options->object_kind == PYTYLIKI_NATIVE_OBJECT_ELF64 &&
        options->abi_kind != PYTYLIKI_NATIVE_ABI_SYSV_AMD64)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "ELF64 v1 output is paired with the System V AMD64 ABI", 0u);
    if (options->object_kind == PYTYLIKI_NATIVE_OBJECT_COFF64 &&
        options->abi_kind != PYTYLIKI_NATIVE_ABI_WIN64)
        return fail_ir(report, PYTYLIKI_NATIVE_UNSUPPORTED,
                       "COFF64 v1 output is paired with the Win64 ABI", 0u);
    if (reset_arena) pytyliki_native_arena_reset_v1(arena);
    status = pytyliki_native_ir_init_v1(&ir, arena);
    if (status != PYTYLIKI_NATIVE_OK)
        return fail_ir(report, status, "compiler arena cannot hold flat IR arrays", 0u);
    status = lower_source_module(module, options->abi_kind, &ir, report, function_name);
    if (status != PYTYLIKI_NATIVE_OK) return status;
    status = emit_function(&ir, options, code, sizeof(code), &code_size, report);
    if (status != PYTYLIKI_NATIVE_OK) return status;
    if (options->object_kind == PYTYLIKI_NATIVE_OBJECT_RAW) {
        if (output->capacity < code_size)
            return fail_ir(report, PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL,
                           "raw-code output buffer is too small", 0u);
        memcpy(output->data, code, code_size);
        output->size = code_size;
        status = PYTYLIKI_NATIVE_OK;
    } else if (options->object_kind == PYTYLIKI_NATIVE_OBJECT_ELF64) {
        status = write_elf64(code, code_size, function_name,
                             options->enable_ibt, output);
    } else {
        status = write_coff64(code, code_size, function_name, output);
    }
    if (status != PYTYLIKI_NATIVE_OK)
        return fail_ir(report, status, "object output buffer is too small or invalid", 0u);
    set_report(report, PYTYLIKI_NATIVE_OK, 0u, 0u,
               "compiled one bounded scalar function; CFG, calls and unwind are not enabled");
    return PYTYLIKI_NATIVE_OK;
}

pytyliki_native_status_v1 pytyliki_native_compile_module_v1(
    const pytyliki_source_module_v1 *module,
    const pytyliki_native_options_v1 *options,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report) {
    int reset_arena = 1;
    if (module != NULL && arena != NULL && arena->memory != NULL) {
        uintptr_t begin = (uintptr_t)arena->memory;
        uintptr_t address = (uintptr_t)module;
        if (address >= begin && address - begin <= arena->capacity &&
            sizeof(*module) <= (size_t)(arena->capacity - (uint32_t)(address - begin)))
            reset_arena = 0;
    }
    return compile_module_internal(module, options, arena, output, report,
                                   reset_arena);
}

const char *pytyliki_native_status_code_v1(pytyliki_native_status_v1 status) {
    static const char *const names[] = {
        "PYT-NATIVE-0000", "PYT-NATIVE-0001", "PYT-NATIVE-0002",
        "PYT-NATIVE-0003", "PYT-NATIVE-0004", "PYT-NATIVE-0005",
        "PYT-NATIVE-0006", "PYT-NATIVE-0007", "PYT-NATIVE-0008",
        "PYT-NATIVE-0009"
    };
    if ((uint32_t)status >= (uint32_t)(sizeof(names) / sizeof(names[0])))
        return "PYT-NATIVE-9999";
    return names[(uint32_t)status];
}
