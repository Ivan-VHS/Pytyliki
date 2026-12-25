#include "pytyliki_tir.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef struct intrinsic_signature {
    uint32_t id;
    uint32_t argument_count;
    uint32_t arguments[PYTYLIKI_SOURCE_MAX_ARGUMENTS];
    uint32_t result_type;
    uint32_t effects;
} intrinsic_signature;

#define SIG(id_value, count, a, b, c, d, e, result, effect_mask) \
    {id_value, count, {a, b, c, d, e}, result, effect_mask}

static const intrinsic_signature INTRINSIC_SIGNATURES[] = {
    SIG(PYTYLIKI_INTRINSIC_MEMORY_COPY, 3u, PYTYLIKI_TYPE_MUT_BYTES, PYTYLIKI_TYPE_BYTES, PYTYLIKI_TYPE_USIZE, 0u, 0u, PYTYLIKI_TYPE_RESULT_VOID, PYTYLIKI_EFFECT_MEMORY_READ | PYTYLIKI_EFFECT_MEMORY_WRITE),
    SIG(PYTYLIKI_INTRINSIC_MEMORY_FILL, 3u, PYTYLIKI_TYPE_MUT_BYTES, PYTYLIKI_TYPE_U8, PYTYLIKI_TYPE_USIZE, 0u, 0u, PYTYLIKI_TYPE_RESULT_VOID, PYTYLIKI_EFFECT_MEMORY_WRITE),
    SIG(PYTYLIKI_INTRINSIC_MEMORY_COMPARE, 3u, PYTYLIKI_TYPE_BYTES, PYTYLIKI_TYPE_BYTES, PYTYLIKI_TYPE_USIZE, 0u, 0u, PYTYLIKI_TYPE_U64, PYTYLIKI_EFFECT_MEMORY_READ),
    SIG(PYTYLIKI_INTRINSIC_MEMORY_SLICE, 3u, PYTYLIKI_TYPE_BYTES, PYTYLIKI_TYPE_USIZE, PYTYLIKI_TYPE_USIZE, 0u, 0u, PYTYLIKI_TYPE_RESULT_BYTES, PYTYLIKI_EFFECT_MEMORY_READ),
    SIG(PYTYLIKI_INTRINSIC_BITS_EXTRACT_U64, 3u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_U32, 0u, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_BITS_INSERT_U64, 4u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_U32, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_BITS_ROTATE_LEFT_U64, 2u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U32, 0u, 0u, 0u, PYTYLIKI_TYPE_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_CHECKED_ADD_U64, 2u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U64, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_CHECKED_SUB_U64, 2u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U64, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_CHECKED_MUL_U64, 2u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U64, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_CHECKED_DIV_U64, 2u, PYTYLIKI_TYPE_U64, PYTYLIKI_TYPE_U64, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_U64, 0u),
    SIG(PYTYLIKI_INTRINSIC_STRING_VALIDATE_UTF8, 1u, PYTYLIKI_TYPE_BYTES, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_BOOL, PYTYLIKI_EFFECT_MEMORY_READ),
    SIG(PYTYLIKI_INTRINSIC_STRING_BYTE_LENGTH, 1u, PYTYLIKI_TYPE_STR, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_USIZE, 0u),
    SIG(PYTYLIKI_INTRINSIC_ATOMIC_LOAD_U32, 2u, PYTYLIKI_TYPE_ATOMIC_U32, PYTYLIKI_TYPE_MEMORY_ORDER, 0u, 0u, 0u, PYTYLIKI_TYPE_U32, PYTYLIKI_EFFECT_CONCURRENCY),
    SIG(PYTYLIKI_INTRINSIC_ATOMIC_STORE_U32, 3u, PYTYLIKI_TYPE_ATOMIC_U32, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_MEMORY_ORDER, 0u, 0u, PYTYLIKI_TYPE_UNIT, PYTYLIKI_EFFECT_CONCURRENCY),
    SIG(PYTYLIKI_INTRINSIC_ATOMIC_FETCH_ADD_U32, 3u, PYTYLIKI_TYPE_ATOMIC_U32, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_MEMORY_ORDER, 0u, 0u, PYTYLIKI_TYPE_U32, PYTYLIKI_EFFECT_CONCURRENCY),
    SIG(PYTYLIKI_INTRINSIC_ATOMIC_COMPARE_EXCHANGE_U32, 5u, PYTYLIKI_TYPE_ATOMIC_U32, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_U32, PYTYLIKI_TYPE_MEMORY_ORDER, PYTYLIKI_TYPE_MEMORY_ORDER, PYTYLIKI_TYPE_BOOL, PYTYLIKI_EFFECT_CONCURRENCY),
    SIG(PYTYLIKI_INTRINSIC_CONCURRENCY_FENCE, 1u, PYTYLIKI_TYPE_MEMORY_ORDER, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_UNIT, PYTYLIKI_EFFECT_CONCURRENCY),
    SIG(PYTYLIKI_INTRINSIC_IO_READ, 2u, PYTYLIKI_TYPE_IO_READER, PYTYLIKI_TYPE_MUT_BYTES, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_USIZE, PYTYLIKI_EFFECT_IO_READ | PYTYLIKI_EFFECT_MEMORY_WRITE),
    SIG(PYTYLIKI_INTRINSIC_IO_WRITE, 2u, PYTYLIKI_TYPE_IO_WRITER, PYTYLIKI_TYPE_BYTES, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_USIZE, PYTYLIKI_EFFECT_IO_WRITE | PYTYLIKI_EFFECT_MEMORY_READ),
    SIG(PYTYLIKI_INTRINSIC_IO_FLUSH, 1u, PYTYLIKI_TYPE_IO_WRITER, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_RESULT_VOID, PYTYLIKI_EFFECT_IO_WRITE),
    SIG(PYTYLIKI_INTRINSIC_TELEMETRY_COUNTER, 3u, PYTYLIKI_TYPE_TELEMETRY_SINK, PYTYLIKI_TYPE_STR, PYTYLIKI_TYPE_U64, 0u, 0u, PYTYLIKI_TYPE_UNIT, PYTYLIKI_EFFECT_TELEMETRY),
    SIG(PYTYLIKI_INTRINSIC_TELEMETRY_EVENT, 3u, PYTYLIKI_TYPE_TELEMETRY_SINK, PYTYLIKI_TYPE_STR, PYTYLIKI_TYPE_U64, 0u, 0u, PYTYLIKI_TYPE_UNIT, PYTYLIKI_EFFECT_TELEMETRY),
    SIG(PYTYLIKI_INTRINSIC_COMPTIME_SIZEOF, 1u, PYTYLIKI_TYPE_STR, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_USIZE, PYTYLIKI_EFFECT_COMPTIME),
    SIG(PYTYLIKI_INTRINSIC_COMPTIME_ALIGNOF, 1u, PYTYLIKI_TYPE_STR, 0u, 0u, 0u, 0u, PYTYLIKI_TYPE_USIZE, PYTYLIKI_EFFECT_COMPTIME),
    SIG(PYTYLIKI_INTRINSIC_COMPTIME_REPEAT_U8, 2u, PYTYLIKI_TYPE_U8, PYTYLIKI_TYPE_USIZE, 0u, 0u, 0u, PYTYLIKI_TYPE_CONST_BYTES, PYTYLIKI_EFFECT_COMPTIME),
    SIG(PYTYLIKI_INTRINSIC_I64_ADD, 2u, PYTYLIKI_TYPE_I64, PYTYLIKI_TYPE_I64, 0u, 0u, 0u, PYTYLIKI_TYPE_I64, 0u),
    SIG(PYTYLIKI_INTRINSIC_I64_SUB, 2u, PYTYLIKI_TYPE_I64, PYTYLIKI_TYPE_I64, 0u, 0u, 0u, PYTYLIKI_TYPE_I64, 0u),
    SIG(PYTYLIKI_INTRINSIC_I64_MUL, 2u, PYTYLIKI_TYPE_I64, PYTYLIKI_TYPE_I64, 0u, 0u, 0u, PYTYLIKI_TYPE_I64, 0u),
    SIG(PYTYLIKI_INTRINSIC_I64_DIV, 2u, PYTYLIKI_TYPE_I64, PYTYLIKI_TYPE_I64, 0u, 0u, 0u, PYTYLIKI_TYPE_I64, 0u)
};

static int valid_type(uint32_t type) {
    return type > (uint32_t)PYTYLIKI_TYPE_INVALID &&
           type <= (uint32_t)PYTYLIKI_TYPE_CONST_BYTES;
}

static int text_terminated(const char *text, size_t capacity) {
    return text != NULL && capacity != 0u &&
           memchr(text, '\0', capacity) != NULL;
}

static int valid_identifier(const char *text, size_t capacity) {
    size_t index;
    if (!text_terminated(text, capacity) || text[0] == '\0') return 0;
    for (index = 0u; text[index] != '\0'; ++index) {
        const unsigned char value = (unsigned char)text[index];
        if (!((value >= (unsigned char)'a' && value <= (unsigned char)'z') ||
              (value >= (unsigned char)'A' && value <= (unsigned char)'Z') ||
              (value >= (unsigned char)'0' && value <= (unsigned char)'9') ||
              value == (unsigned char)'_' || value == (unsigned char)'.')) return 0;
    }
    return 1;
}

#define PYTYLIKI_TIR_KNOWN_EFFECTS \
    (PYTYLIKI_EFFECT_MEMORY_READ | PYTYLIKI_EFFECT_MEMORY_WRITE | \
     PYTYLIKI_EFFECT_CONCURRENCY | PYTYLIKI_EFFECT_IO_READ | \
     PYTYLIKI_EFFECT_IO_WRITE | PYTYLIKI_EFFECT_TELEMETRY | \
     PYTYLIKI_EFFECT_COMPTIME)

static void report_reset(pytyliki_tir_report_v1 *report) {
    if (report == NULL) return;
    memset(report, 0, sizeof(*report));
    report->struct_size = (uint32_t)sizeof(*report);
}

static pytyliki_tir_status_v1 fail(
    pytyliki_tir_report_v1 *report,
    pytyliki_tir_status_v1 status,
    uint32_t function_index,
    uint32_t instruction_index,
    pytyliki_source_span_v1 span,
    const char *message) {
    if (report != NULL) {
        report->status = (uint32_t)status;
        report->function_index = function_index;
        report->instruction_index = instruction_index;
        report->span = span;
        (void)snprintf(report->message, sizeof(report->message), "%s", message);
    }
    return status;
}

static const intrinsic_signature *find_signature(uint32_t id) {
    size_t index;
    for (index = 0u; index < sizeof(INTRINSIC_SIGNATURES) / sizeof(INTRINSIC_SIGNATURES[0]); ++index) {
        if (INTRINSIC_SIGNATURES[index].id == id) return &INTRINSIC_SIGNATURES[index];
    }
    return NULL;
}

static int source_slot(const pytyliki_source_function_v1 *function,
                       const char *name, uint32_t *slot_out) {
    uint32_t index;
    for (index = 0u; index < function->parameter_count; ++index) {
        if (strcmp(function->parameters[index].name, name) == 0) {
            *slot_out = index;
            return 1;
        }
    }
    for (index = 0u; index < function->local_count; ++index) {
        if (strcmp(function->locals[index].name, name) == 0) {
            *slot_out = function->parameter_count + index;
            return 1;
        }
    }
    return 0;
}

static uint32_t expected_argument_type(uint32_t intrinsic_id,
                                       uint32_t argument_index) {
    const intrinsic_signature *signature = find_signature(intrinsic_id);
    if (signature == NULL || argument_index >= signature->argument_count) return 0u;
    return signature->arguments[argument_index];
}

static pytyliki_tir_status_v1 lower_operand(
    const pytyliki_source_function_v1 *source_function,
    const pytyliki_source_value_v1 *source_value,
    uint32_t expected_type,
    pytyliki_tir_operand_v1 *output,
    pytyliki_tir_report_v1 *report,
    uint32_t function_index,
    uint32_t instruction_index) {
    memset(output, 0, sizeof(*output));
    output->type = source_value->type != 0u ? source_value->type : expected_type;
    output->slot = PYTYLIKI_TIR_NO_SLOT;
    switch ((pytyliki_source_value_kind_v1)source_value->kind) {
        case PYTYLIKI_VALUE_VARIABLE:
            output->kind = PYTYLIKI_TIR_OPERAND_SLOT;
            if (!source_slot(source_function, source_value->text, &output->slot)) {
                return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                            instruction_index, source_value->span,
                            "source variable has no IR slot");
            }
            break;
        case PYTYLIKI_VALUE_INTEGER:
            output->kind = PYTYLIKI_TIR_OPERAND_INTEGER;
            output->immediate = source_value->integer;
            break;
        case PYTYLIKI_VALUE_STRING:
            output->kind = PYTYLIKI_TIR_OPERAND_STRING;
            (void)snprintf(output->text, sizeof(output->text), "%s", source_value->text);
            break;
        case PYTYLIKI_VALUE_BOOLEAN:
            output->kind = PYTYLIKI_TIR_OPERAND_BOOLEAN;
            output->immediate = source_value->integer;
            break;
        case PYTYLIKI_VALUE_MEMORY_ORDER:
            output->kind = PYTYLIKI_TIR_OPERAND_MEMORY_ORDER;
            output->immediate = source_value->integer;
            break;
        default:
            return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                        instruction_index, source_value->span,
                        "unsupported source operand kind");
    }
    if (!valid_type(output->type)) {
        return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index,
                    instruction_index, source_value->span,
                    "IR operand has no valid resolved type");
    }
    return PYTYLIKI_TIR_OK;
}

static int source_function_index(const pytyliki_source_module_v1 *module,
                                 const char *name, uint32_t *index_out) {
    uint32_t index;
    for (index = 0u; index < module->function_count; ++index) {
        if (strcmp(module->functions[index].name, name) == 0) {
            *index_out = index;
            return 1;
        }
    }
    return 0;
}

static pytyliki_tir_status_v1 lower_instruction(
    const pytyliki_source_module_v1 *source_module,
    uint32_t function_index,
    const pytyliki_source_operation_v1 *source_operation,
    pytyliki_tir_instruction_v1 *output,
    pytyliki_tir_report_v1 *report) {
    const pytyliki_source_function_v1 *source_function =
        &source_module->functions[function_index];
    uint32_t index;
    memset(output, 0, sizeof(*output));
    output->span = source_operation->span;
    output->result_slot = PYTYLIKI_TIR_NO_SLOT;
    output->callee_index = PYTYLIKI_TIR_NO_SLOT;

    if (source_operation->statement_kind == PYTYLIKI_STATEMENT_RETURN_UNIT) {
        output->opcode = PYTYLIKI_TIR_OP_RETURN_UNIT;
        output->result_type = PYTYLIKI_TYPE_UNIT;
        return PYTYLIKI_TIR_OK;
    }
    if (source_operation->statement_kind == PYTYLIKI_STATEMENT_RETURN_VALUE) {
        output->opcode = PYTYLIKI_TIR_OP_RETURN_VALUE;
        output->result_type = source_operation->arguments[0].type;
        output->operand_count = 1u;
        return lower_operand(source_function, &source_operation->arguments[0],
                             output->result_type, &output->operands[0], report,
                             function_index, source_function->operation_count);
    }

    output->opcode = source_operation->intrinsic_id != 0u
        ? PYTYLIKI_TIR_OP_INTRINSIC : PYTYLIKI_TIR_OP_FUNCTION_CALL;
    output->intrinsic_id = source_operation->intrinsic_id;
    if (output->opcode == PYTYLIKI_TIR_OP_INTRINSIC) {
        const intrinsic_signature *signature = find_signature(output->intrinsic_id);
        if (signature == NULL) {
            return fail(report, PYTYLIKI_TIR_BAD_CALL, function_index,
                        source_function->operation_count, source_operation->span,
                        "intrinsic is not registered in typed IR v1");
        }
        output->result_type = signature->result_type;
    } else {
        if (!source_function_index(source_module, source_operation->callee,
                                   &output->callee_index)) {
            return fail(report, PYTYLIKI_TIR_BAD_CALL, function_index,
                        source_function->operation_count, source_operation->span,
                        "function call target is missing from typed IR module");
        }
        output->result_type =
            source_module->functions[output->callee_index].return_type;
    }

    if (source_operation->statement_kind == PYTYLIKI_STATEMENT_BIND) {
        uint32_t local_index;
        int found = 0;
        for (local_index = 0u; local_index < source_function->local_count; ++local_index) {
            if (strcmp(source_function->locals[local_index].name,
                       source_operation->binding_name) == 0) {
                output->result_slot = source_function->parameter_count + local_index;
                found = 1;
                break;
            }
        }
        if (!found) {
            return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                        source_function->operation_count, source_operation->span,
                        "local binding does not have a declared slot");
        }
        if (output->result_type != source_operation->result_type) {
            return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                        source_function->operation_count, source_operation->span,
                        "source binding type differs from intrinsic result type");
        }
    } else if (source_operation->statement_kind ==
               PYTYLIKI_STATEMENT_RETURN_CALL) {
        output->flags |= PYTYLIKI_TIR_FLAG_RETURN_RESULT;
    }

    output->operand_count = source_operation->argument_count;
    if (output->operand_count > PYTYLIKI_SOURCE_MAX_ARGUMENTS) {
        return fail(report, PYTYLIKI_TIR_LIMIT_EXCEEDED, function_index,
                    source_function->operation_count, source_operation->span,
                    "IR argument count exceeds the fixed limit");
    }
    for (index = 0u; index < output->operand_count; ++index) {
        const uint32_t expected = output->opcode == PYTYLIKI_TIR_OP_INTRINSIC
            ? expected_argument_type(output->intrinsic_id, index)
            : source_module->functions[output->callee_index].parameters[index].type;
        pytyliki_tir_status_v1 status = lower_operand(
            source_function, &source_operation->arguments[index], expected,
            &output->operands[index], report, function_index,
            source_function->operation_count);
        if (status != PYTYLIKI_TIR_OK) return status;
    }
    return PYTYLIKI_TIR_OK;
}

static int span_valid(const pytyliki_source_span_v1 *span,
                      uint32_t source_bytes) {
    return span->line != 0u && span->column != 0u &&
           span->byte_offset <= source_bytes &&
           span->byte_length <= source_bytes - span->byte_offset;
}

static int integer_fits_type(uint64_t value, uint32_t type) {
    switch ((pytyliki_source_type_v1)type) {
        case PYTYLIKI_TYPE_U8: return value <= UINT8_MAX;
        case PYTYLIKI_TYPE_U16: return value <= UINT16_MAX;
        case PYTYLIKI_TYPE_U32: return value <= UINT32_MAX;
        case PYTYLIKI_TYPE_I64: return value <= (uint64_t)INT64_MAX;
        case PYTYLIKI_TYPE_U64:
        case PYTYLIKI_TYPE_USIZE: return 1;
        default: return 0;
    }
}

static int visit_function(const pytyliki_tir_module_v1 *module,
                          uint32_t index, uint8_t marks[PYTYLIKI_TIR_MAX_FUNCTIONS],
                          pytyliki_tir_report_v1 *report) {
    const pytyliki_tir_function_v1 *function = &module->functions[index];
    uint32_t instruction_index;
    if (marks[index] == 1u) {
        (void)fail(report, PYTYLIKI_TIR_RECURSION, index, 0u, function->span,
                   "recursive call graph is not supported by Core v1");
        return 0;
    }
    if (marks[index] == 2u) return 1;
    marks[index] = 1u;
    for (instruction_index = 0u; instruction_index < function->instruction_count;
         ++instruction_index) {
        const pytyliki_tir_instruction_v1 *instruction =
            &function->instructions[instruction_index];
        if (instruction->opcode == PYTYLIKI_TIR_OP_FUNCTION_CALL &&
            !visit_function(module, instruction->callee_index, marks, report)) {
            return 0;
        }
    }
    marks[index] = 2u;
    return 1;
}

pytyliki_tir_status_v1 pytyliki_tir_verify_v1(
    const pytyliki_tir_module_v1 *module,
    pytyliki_tir_report_v1 *report) {
    uint8_t marks[PYTYLIKI_TIR_MAX_FUNCTIONS] = {0u};
    uint32_t function_index;
    uint32_t total_instructions = 0u;
    report_reset(report);
    if (module == NULL || report == NULL) return PYTYLIKI_TIR_INVALID_ARGUMENT;
    if (module->abi_version != PYTYLIKI_TIR_ABI_V1 ||
        module->struct_size != sizeof(*module)) {
        return fail(report, PYTYLIKI_TIR_BAD_VERSION, 0u, 0u,
                    (pytyliki_source_span_v1){0u,0u,0u,0u},
                    "typed IR ABI version or structure size is invalid");
    }
    if (module->function_count == 0u ||
        module->function_count > PYTYLIKI_TIR_MAX_FUNCTIONS ||
        module->source_bytes == 0u ||
        !valid_identifier(module->module_name, sizeof(module->module_name)) ||
        !text_terminated(module->target, sizeof(module->target)) ||
        strcmp(module->target, "x86_64") != 0) {
        return fail(report, PYTYLIKI_TIR_LIMIT_EXCEEDED, 0u, 0u,
                    (pytyliki_source_span_v1){0u,0u,0u,0u},
                    "typed IR module header is outside the supported profile");
    }
    for (function_index = 0u; function_index < module->function_count;
         ++function_index) {
        const pytyliki_tir_function_v1 *function =
            &module->functions[function_index];
        uint8_t defined[PYTYLIKI_TIR_MAX_SLOTS] = {0u};
        uint32_t defined_locals = 0u;
        uint32_t instruction_index;
        uint32_t observed_effects = 0u;
        uint32_t return_count = 0u;
        uint32_t prior_function;
        if (!valid_identifier(function->name, sizeof(function->name)) ||
            !valid_type(function->return_type) ||
            function->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
            function->local_count > PYTYLIKI_SOURCE_MAX_LOCALS ||
            function->slot_count != function->parameter_count + function->local_count ||
            function->instruction_count == 0u ||
            function->instruction_count > PYTYLIKI_TIR_MAX_INSTRUCTIONS ||
            !span_valid(&function->span, module->source_bytes)) {
            return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index, 0u,
                        function->span, "function header or source span is invalid");
        }
        if ((function->effects & ~PYTYLIKI_TIR_KNOWN_EFFECTS) != 0u ||
            function->is_comptime > 1u ||
            (function->is_comptime != 0u &&
             function->effects != PYTYLIKI_EFFECT_COMPTIME) ||
            (function->is_comptime == 0u &&
             (function->effects & PYTYLIKI_EFFECT_COMPTIME) != 0u)) {
            return fail(report, PYTYLIKI_TIR_BAD_EFFECT, function_index, 0u,
                        function->span, "function effect mask or comptime contract is invalid");
        }
        for (prior_function = 0u; prior_function < function_index; ++prior_function) {
            if (strcmp(module->functions[prior_function].name, function->name) == 0) {
                return fail(report, PYTYLIKI_TIR_BAD_NAME, function_index, 0u,
                            function->span, "duplicate function name in typed IR module");
            }
        }
        for (uint32_t local_index = 0u;
             local_index < function->local_count; ++local_index) {
            if (!valid_type(function->local_types[local_index])) {
                return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index, 0u,
                            function->span, "function local type is invalid");
            }
        }
        for (uint32_t parameter_index = 0u;
             parameter_index < function->parameter_count; ++parameter_index) {
            if (!valid_type(function->parameter_types[parameter_index])) {
                return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index, 0u,
                            function->span, "function parameter type is invalid");
            }
            defined[parameter_index] = 1u;
        }
        for (instruction_index = 0u;
             instruction_index < function->instruction_count; ++instruction_index) {
            const pytyliki_tir_instruction_v1 *instruction =
                &function->instructions[instruction_index];
            uint32_t operand_index;
            const int is_last = instruction_index + 1u == function->instruction_count;
            if (!span_valid(&instruction->span, module->source_bytes) ||
                instruction->operand_count > PYTYLIKI_SOURCE_MAX_ARGUMENTS ||
                instruction->reserved != 0u ||
                (instruction->flags & ~PYTYLIKI_TIR_FLAG_RETURN_RESULT) != 0u) {
                return fail(report, PYTYLIKI_TIR_BAD_SPAN, function_index,
                            instruction_index, instruction->span,
                            "instruction span or operand count is invalid");
            }
            for (operand_index = 0u; operand_index < instruction->operand_count;
                 ++operand_index) {
                const pytyliki_tir_operand_v1 *operand =
                    &instruction->operands[operand_index];
                if (operand->reserved != 0u) {
                    return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                instruction_index, instruction->span,
                                "operand reserved field must be zero");
                }
                if (!valid_type(operand->type)) {
                    return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index,
                                instruction_index, instruction->span,
                                "operand type is invalid");
                }
                if (operand->kind == PYTYLIKI_TIR_OPERAND_SLOT) {
                    uint32_t expected_slot_type;
                    if (operand->slot >= function->slot_count ||
                        defined[operand->slot] == 0u) {
                        return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                    instruction_index, instruction->span,
                                    "operand references an undefined slot");
                    }
                    expected_slot_type = operand->slot < function->parameter_count
                        ? function->parameter_types[operand->slot]
                        : function->local_types[operand->slot - function->parameter_count];
                    if (operand->type != expected_slot_type) {
                        return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index,
                                    instruction_index, instruction->span,
                                    "operand type differs from the referenced slot type");
                    }
                } else if (operand->kind == PYTYLIKI_TIR_OPERAND_INTEGER) {
                    if (!integer_fits_type(operand->immediate, operand->type)) {
                        return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                    instruction_index, instruction->span,
                                    "integer immediate is outside its declared type");
                    }
                } else if (operand->kind == PYTYLIKI_TIR_OPERAND_STRING) {
                    if (operand->type != PYTYLIKI_TYPE_STR ||
                        !text_terminated(operand->text, sizeof(operand->text))) {
                        return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                    instruction_index, instruction->span,
                                    "string operand is malformed");
                    }
                } else if (operand->kind == PYTYLIKI_TIR_OPERAND_BOOLEAN) {
                    if (operand->type != PYTYLIKI_TYPE_BOOL || operand->immediate > 1u) {
                        return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                    instruction_index, instruction->span,
                                    "boolean operand is malformed");
                    }
                } else if (operand->kind == PYTYLIKI_TIR_OPERAND_MEMORY_ORDER) {
                    if (operand->type != PYTYLIKI_TYPE_MEMORY_ORDER ||
                        operand->immediate > 5u) {
                        return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                    instruction_index, instruction->span,
                                    "memory-order operand is malformed");
                    }
                } else {
                    return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                instruction_index, instruction->span,
                                "operand kind is not defined by typed IR v1");
                }
            }

            if (instruction->opcode == PYTYLIKI_TIR_OP_INTRINSIC) {
                const intrinsic_signature *signature =
                    find_signature(instruction->intrinsic_id);
                if (signature == NULL ||
                    instruction->operand_count != signature->argument_count ||
                    instruction->result_type != signature->result_type) {
                    return fail(report, PYTYLIKI_TIR_BAD_CALL, function_index,
                                instruction_index, instruction->span,
                                "intrinsic signature or result type failed independent verification");
                }
                for (operand_index = 0u; operand_index < signature->argument_count;
                     ++operand_index) {
                    if (instruction->operands[operand_index].type !=
                        signature->arguments[operand_index]) {
                        return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index,
                                    instruction_index, instruction->span,
                                    "intrinsic operand type differs from the canonical signature");
                    }
                }
                observed_effects |= signature->effects;
                if ((instruction->flags & PYTYLIKI_TIR_FLAG_RETURN_RESULT) != 0u) {
                    if (!is_last || instruction->result_slot != PYTYLIKI_TIR_NO_SLOT ||
                        instruction->result_type != function->return_type) {
                        return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                    instruction_index, instruction->span,
                                    "returning intrinsic does not match the function result");
                    }
                    ++return_count;
                } else if (instruction->result_slot != PYTYLIKI_TIR_NO_SLOT) {
                    const uint32_t expected_slot =
                        function->parameter_count + defined_locals;
                    if (instruction->result_slot != expected_slot ||
                        instruction->result_slot >= function->slot_count ||
                        instruction->result_type !=
                            function->local_types[defined_locals]) {
                        return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                    instruction_index, instruction->span,
                                    "intrinsic result slot is not the next declared local");
                    }
                    defined[instruction->result_slot] = 1u;
                    ++defined_locals;
                } else if (instruction->result_type != PYTYLIKI_TYPE_UNIT) {
                    return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                instruction_index, instruction->span,
                                "discarded non-unit intrinsic result");
                }
            } else if (instruction->opcode == PYTYLIKI_TIR_OP_FUNCTION_CALL) {
                const pytyliki_tir_function_v1 *callee;
                if (instruction->callee_index >= module->function_count) {
                    return fail(report, PYTYLIKI_TIR_BAD_CALL, function_index,
                                instruction_index, instruction->span,
                                "function-call index is outside the module");
                }
                callee = &module->functions[instruction->callee_index];
                if (instruction->operand_count != callee->parameter_count ||
                    instruction->result_type != callee->return_type ||
                    (((instruction->flags & PYTYLIKI_TIR_FLAG_RETURN_RESULT) == 0u) &&
                     instruction->result_slot == PYTYLIKI_TIR_NO_SLOT &&
                     callee->return_type != PYTYLIKI_TYPE_UNIT)) {
                    return fail(report, PYTYLIKI_TIR_BAD_CALL, function_index,
                                instruction_index, instruction->span,
                                "function-call shape is not valid");
                }
                for (operand_index = 0u; operand_index < callee->parameter_count;
                     ++operand_index) {
                    if (instruction->operands[operand_index].type !=
                        callee->parameter_types[operand_index]) {
                        return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index,
                                    instruction_index, instruction->span,
                                    "function-call argument type does not match the callee");
                    }
                }
                observed_effects |= callee->effects;
                if ((instruction->flags & PYTYLIKI_TIR_FLAG_RETURN_RESULT) != 0u) {
                    if (!is_last || instruction->result_type != function->return_type ||
                        instruction->result_slot != PYTYLIKI_TIR_NO_SLOT) {
                        return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                    instruction_index, instruction->span,
                                    "returning function call does not match the function result");
                    }
                    ++return_count;
                } else if (instruction->result_slot != PYTYLIKI_TIR_NO_SLOT) {
                    const uint32_t expected_slot =
                        function->parameter_count + defined_locals;
                    if (instruction->result_slot != expected_slot ||
                        instruction->result_slot >= function->slot_count ||
                        instruction->result_type != function->local_types[defined_locals]) {
                        return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                    instruction_index, instruction->span,
                                    "function result slot is not the next declared local");
                    }
                    defined[instruction->result_slot] = 1u;
                    ++defined_locals;
                } else if (instruction->result_type != PYTYLIKI_TYPE_UNIT) {
                    return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                instruction_index, instruction->span,
                                "discarded non-unit function result");
                }
            } else if (instruction->opcode == PYTYLIKI_TIR_OP_RETURN_VALUE) {
                if (!is_last || instruction->operand_count != 1u ||
                    instruction->operands[0].type != function->return_type ||
                    instruction->result_type != function->return_type ||
                    instruction->result_slot != PYTYLIKI_TIR_NO_SLOT) {
                    return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                instruction_index, instruction->span,
                                "return value does not match the function return type");
                }
                ++return_count;
            } else if (instruction->opcode == PYTYLIKI_TIR_OP_RETURN_UNIT) {
                if (!is_last || instruction->operand_count != 0u ||
                    function->return_type != PYTYLIKI_TYPE_UNIT ||
                    instruction->result_type != PYTYLIKI_TYPE_UNIT) {
                    return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index,
                                instruction_index, instruction->span,
                                "unit return is invalid for this function");
                }
                ++return_count;
            } else {
                return fail(report, PYTYLIKI_TIR_BAD_CONTROL_FLOW, function_index,
                            instruction_index, instruction->span,
                            "unknown typed IR opcode");
            }
        }
        if (defined_locals != function->local_count || return_count != 1u ||
            (function->effects & observed_effects) != observed_effects) {
            return fail(report,
                        defined_locals != function->local_count
                            ? PYTYLIKI_TIR_BAD_RESULT : PYTYLIKI_TIR_BAD_EFFECT,
                        function_index, function->instruction_count - 1u,
                        function->span,
                        "local definition count, return count or declared effects are inconsistent");
        }
        total_instructions += function->instruction_count;
    }
    if (total_instructions != module->instruction_count) {
        return fail(report, PYTYLIKI_TIR_LIMIT_EXCEEDED, 0u, 0u,
                    (pytyliki_source_span_v1){0u,0u,0u,0u},
                    "module instruction count does not match its functions");
    }
    for (function_index = 0u; function_index < module->function_count;
         ++function_index) {
        if (!visit_function(module, function_index, marks, report)) {
            return (pytyliki_tir_status_v1)report->status;
        }
    }
    report->status = PYTYLIKI_TIR_OK;
    return PYTYLIKI_TIR_OK;
}

pytyliki_tir_status_v1 pytyliki_tir_build_v1(
    const pytyliki_source_module_v1 *source_module,
    size_t source_bytes,
    pytyliki_tir_module_v1 *output,
    pytyliki_tir_report_v1 *report) {
    uint32_t function_index;
    uint32_t instruction_total = 0u;
    report_reset(report);
    if (source_module == NULL || output == NULL || report == NULL)
        return PYTYLIKI_TIR_INVALID_ARGUMENT;
    memset(output, 0, sizeof(*output));
    if (source_module->abi_version != PYTYLIKI_SOURCE_ABI_V1 ||
        source_module->struct_size != sizeof(*source_module) ||
        source_bytes == 0u || source_bytes > PYTYLIKI_SOURCE_MAX_BYTES ||
        source_module->function_count == 0u ||
        source_module->function_count > PYTYLIKI_TIR_MAX_FUNCTIONS) {
        return fail(report, PYTYLIKI_TIR_BAD_VERSION, 0u, 0u,
                    (pytyliki_source_span_v1){0u,0u,0u,0u},
                    "source module version, size or source bounds are invalid");
    }
    if (!valid_identifier(source_module->module_name,
                          sizeof(source_module->module_name)) ||
        !text_terminated(source_module->target, sizeof(source_module->target)) ||
        strcmp(source_module->target, "x86_64") != 0) {
        return fail(report, PYTYLIKI_TIR_BAD_NAME, 0u, 0u,
                    source_module->module_span,
                    "source module name or target is invalid for typed IR v1");
    }
    output->struct_size = (uint32_t)sizeof(*output);
    output->abi_version = PYTYLIKI_TIR_ABI_V1;
    output->function_count = source_module->function_count;
    output->source_bytes = (uint32_t)source_bytes;
    (void)snprintf(output->module_name, sizeof(output->module_name), "%s",
                   source_module->module_name);
    (void)snprintf(output->target, sizeof(output->target), "%s",
                   source_module->target);
    for (function_index = 0u; function_index < source_module->function_count;
         ++function_index) {
        const pytyliki_source_function_v1 *source_function =
            &source_module->functions[function_index];
        pytyliki_tir_function_v1 *function = &output->functions[function_index];
        uint32_t index;
        if (!valid_identifier(source_function->name,
                              sizeof(source_function->name)) ||
            source_function->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
            source_function->local_count > PYTYLIKI_SOURCE_MAX_LOCALS ||
            source_function->operation_count == 0u ||
            source_function->operation_count > PYTYLIKI_TIR_MAX_INSTRUCTIONS ||
            !valid_type(source_function->return_type) ||
            source_function->is_comptime > 1u ||
            (source_function->effects & ~PYTYLIKI_TIR_KNOWN_EFFECTS) != 0u) {
            return fail(report, PYTYLIKI_TIR_BAD_RESULT, function_index, 0u,
                        source_function->span,
                        "source function header is malformed");
        }
        for (index = 0u; index < source_function->parameter_count; ++index) {
            if (!valid_identifier(source_function->parameters[index].name,
                                  sizeof(source_function->parameters[index].name)) ||
                !valid_type(source_function->parameters[index].type)) {
                return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index, 0u,
                            source_function->span,
                            "source parameter name or type is malformed");
            }
        }
        for (index = 0u; index < source_function->local_count; ++index) {
            if (!valid_identifier(source_function->locals[index].name,
                                  sizeof(source_function->locals[index].name)) ||
                !valid_type(source_function->locals[index].type)) {
                return fail(report, PYTYLIKI_TIR_BAD_TYPE, function_index, 0u,
                            source_function->span,
                            "source local name or type is malformed");
            }
        }
        for (index = 0u; index < source_function->operation_count; ++index) {
            const pytyliki_source_operation_v1 *operation =
                &source_function->operations[index];
            if (!text_terminated(operation->callee, sizeof(operation->callee)) ||
                !text_terminated(operation->binding_name,
                                 sizeof(operation->binding_name)) ||
                operation->argument_count > PYTYLIKI_SOURCE_MAX_ARGUMENTS) {
                return fail(report, PYTYLIKI_TIR_BAD_NAME, function_index, index,
                            operation->span,
                            "source operation strings or argument count are malformed");
            }
            for (uint32_t argument_index = 0u;
                 argument_index < operation->argument_count; ++argument_index) {
                if (!text_terminated(operation->arguments[argument_index].text,
                                     sizeof(operation->arguments[argument_index].text))) {
                    return fail(report, PYTYLIKI_TIR_BAD_OPERAND, function_index,
                                index, operation->arguments[argument_index].span,
                                "source operand text is not terminated");
                }
            }
        }
        function->span = source_function->span;
        (void)snprintf(function->name, sizeof(function->name), "%s",
                       source_function->name);
        function->return_type = source_function->return_type;
        function->effects = source_function->effects;
        function->is_comptime = source_function->is_comptime;
        function->parameter_count = source_function->parameter_count;
        function->local_count = source_function->local_count;
        function->slot_count = function->parameter_count + function->local_count;
        function->instruction_count = source_function->operation_count;
        if (function->instruction_count > PYTYLIKI_TIR_MAX_INSTRUCTIONS ||
            function->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
            function->local_count > PYTYLIKI_SOURCE_MAX_LOCALS) {
            return fail(report, PYTYLIKI_TIR_LIMIT_EXCEEDED, function_index, 0u,
                        function->span, "source function exceeds typed IR limits");
        }
        for (index = 0u; index < function->parameter_count; ++index)
            function->parameter_types[index] = source_function->parameters[index].type;
        for (index = 0u; index < function->local_count; ++index)
            function->local_types[index] = source_function->locals[index].type;
        for (index = 0u; index < function->instruction_count; ++index) {
            pytyliki_tir_status_v1 status = lower_instruction(
                source_module, function_index,
                &source_function->operations[index],
                &function->instructions[index], report);
            if (status != PYTYLIKI_TIR_OK) return status;
        }
        instruction_total += function->instruction_count;
    }
    output->instruction_count = instruction_total;
    return pytyliki_tir_verify_v1(output, report);
}

const char *pytyliki_tir_status_name_v1(pytyliki_tir_status_v1 status) {
    static const char *const names[] = {
        "ok", "invalid argument", "limit exceeded", "bad ABI version",
        "invalid name", "invalid source span", "invalid type",
        "invalid operand", "invalid result", "invalid effect",
        "invalid call", "recursive call graph", "invalid control flow"
    };
    return (unsigned)status < sizeof(names) / sizeof(names[0])
        ? names[(unsigned)status] : "unknown typed IR status";
}
