#include "pytyliki_ir.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct ir_writer {
    char *output;
    size_t capacity;
    size_t used;
    pytyliki_ir_report_v1 *report;
    pytyliki_ir_status_v1 status;
} ir_writer;

static int ir_write(ir_writer *writer, const char *format, ...) {
    int written;
    va_list arguments;
    size_t remaining;

    if (writer->status != PYTYLIKI_IR_OK) return 0;
    if (writer->used >= writer->capacity) {
        writer->status = PYTYLIKI_IR_OUTPUT_LIMIT;
        (void)snprintf(writer->report->message,
                       sizeof(writer->report->message),
                       "IR output buffer is exhausted");
        return 0;
    }

    remaining = writer->capacity - writer->used;
    va_start(arguments, format);
    written = vsnprintf(writer->output + writer->used, remaining,
                        format, arguments);
    va_end(arguments);

    if (written < 0 || (size_t)written >= remaining) {
        writer->status = PYTYLIKI_IR_OUTPUT_LIMIT;
        (void)snprintf(writer->report->message,
                       sizeof(writer->report->message),
                       "IR output exceeds the caller-owned buffer");
        return 0;
    }
    writer->used += (size_t)written;
    return 1;
}

static int find_parameter_index(
    const pytyliki_source_function_v1 *function,
    const char *name, uint32_t *index) {
    uint32_t item;
    for (item = 0u; item < function->parameter_count; ++item) {
        if (strcmp(function->parameters[item].name, name) == 0) {
            *index = item;
            return 1;
        }
    }
    return 0;
}

static int find_local_index(
    const pytyliki_source_function_v1 *function,
    const char *name, uint32_t *index) {
    uint32_t item;
    for (item = 0u; item < function->local_count; ++item) {
        if (strcmp(function->locals[item].name, name) == 0) {
            *index = item;
            return 1;
        }
    }
    return 0;
}

static int emit_string(ir_writer *writer, const char *value) {
    const unsigned char *cursor = (const unsigned char *)value;
    if (!ir_write(writer, "\"")) return 0;
    while (*cursor != 0u) {
        unsigned char byte = *cursor++;
        if (byte == (unsigned char)'"' || byte == (unsigned char)'\\') {
            if (!ir_write(writer, "\\%c", (char)byte)) return 0;
        } else if (byte == (unsigned char)'\n') {
            if (!ir_write(writer, "\\n")) return 0;
        } else if (byte == (unsigned char)'\r') {
            if (!ir_write(writer, "\\r")) return 0;
        } else if (byte == (unsigned char)'\t') {
            if (!ir_write(writer, "\\t")) return 0;
        } else if (byte < 0x20u || byte > 0x7eu) {
            if (!ir_write(writer, "\\x%02x", (unsigned)byte)) return 0;
        } else if (!ir_write(writer, "%c", (char)byte)) {
            return 0;
        }
    }
    return ir_write(writer, "\"");
}

static const char *memory_order_name(uint64_t value) {
    static const char *const names[] = {
        "relaxed", "consume", "acquire", "release", "acq_rel", "seq_cst"
    };
    return value < (sizeof(names) / sizeof(names[0]))
        ? names[(size_t)value] : "invalid";
}

static int emit_value(
    ir_writer *writer,
    const pytyliki_source_function_v1 *function,
    const pytyliki_source_value_v1 *value) {
    uint32_t index;
    switch ((pytyliki_source_value_kind_v1)value->kind) {
    case PYTYLIKI_VALUE_VARIABLE:
        if (find_parameter_index(function, value->text, &index))
            return ir_write(writer, "%%arg%u", index);
        if (find_local_index(function, value->text, &index))
            return ir_write(writer, "%%v%u", index);
        return 0;
    case PYTYLIKI_VALUE_INTEGER:
        return ir_write(writer, "imm 0x%016llx",
                        (unsigned long long)value->integer);
    case PYTYLIKI_VALUE_STRING:
        return ir_write(writer, "str ") && emit_string(writer, value->text);
    case PYTYLIKI_VALUE_BOOLEAN:
        return ir_write(writer, "bool %s",
                        value->integer != 0u ? "true" : "false");
    case PYTYLIKI_VALUE_MEMORY_ORDER:
        return ir_write(writer, "memory_order %s",
                        memory_order_name(value->integer));
    default:
        return 0;
    }
}

static int emit_call(
    ir_writer *writer,
    const pytyliki_source_function_v1 *function,
    const pytyliki_source_operation_v1 *operation) {
    uint32_t argument;
    if (!ir_write(writer, "call @%s(", operation->callee)) return 0;
    for (argument = 0u; argument < operation->argument_count; ++argument) {
        if (argument != 0u && !ir_write(writer, ", ")) return 0;
        if (!emit_value(writer, function, &operation->arguments[argument]))
            return 0;
    }
    return ir_write(writer, ")");
}

static int emit_constant(
    ir_writer *writer,
    const pytyliki_source_operation_v1 *operation,
    const char *result_name) {
    uint32_t index;
    if (operation->result_type == PYTYLIKI_TYPE_CONST_BYTES) {
        if (!ir_write(writer, "  %s = constant const_bytes [%u]",
                      result_name, operation->generated_length)) return 0;
        for (index = 0u; index < operation->generated_length; ++index) {
            if (!ir_write(writer, "%s%02x",
                          index == 0u ? " " : ", ",
                          (unsigned)operation->generated_bytes[index]))
                return 0;
        }
        return ir_write(writer, "\n");
    }
    return ir_write(writer, "  %s = constant %s 0x%016llx\n",
                    result_name,
                    pytyliki_source_type_name_v1(
                        (pytyliki_source_type_v1)operation->result_type),
                    (unsigned long long)operation->constant_value);
}

static int emit_function(
    ir_writer *writer,
    const pytyliki_source_function_v1 *function,
    uint32_t function_index) {
    uint32_t index;
    uint32_t next_value = function->local_count;

    writer->report->function_index = function_index;
    if (function->is_comptime != 0u && !ir_write(writer, "comptime "))
        return 0;
    if (!ir_write(writer, "fn @%s(", function->name)) return 0;
    for (index = 0u; index < function->parameter_count; ++index) {
        if (index != 0u && !ir_write(writer, ", ")) return 0;
        if (!ir_write(writer, "%%arg%u: %s", index,
                      pytyliki_source_type_name_v1(
                          (pytyliki_source_type_v1)
                              function->parameters[index].type)))
            return 0;
    }
    if (!ir_write(writer, ") -> %s effects(0x%08x) {\n",
                  pytyliki_source_type_name_v1(
                      (pytyliki_source_type_v1)function->return_type),
                  function->effects) ||
        !ir_write(writer, "bb0:\n")) return 0;

    for (index = 0u; index < function->operation_count; ++index) {
        const pytyliki_source_operation_v1 *operation =
            &function->operations[index];
        char result_name[24];
        uint32_t local_index;

        writer->report->operation_index = index;
        switch ((pytyliki_source_statement_kind_v1)
                    operation->statement_kind) {
        case PYTYLIKI_STATEMENT_BIND:
            if (!find_local_index(function, operation->binding_name,
                                  &local_index) ||
                local_index >= function->local_count) return 0;
            (void)snprintf(result_name, sizeof(result_name),
                           "%%v%u", local_index);
            if (operation->constant_valid != 0u) {
                if (!emit_constant(writer, operation, result_name)) return 0;
            } else if (!ir_write(writer, "  %s = ", result_name) ||
                       !emit_call(writer, function, operation) ||
                       !ir_write(writer, " : %s\n",
                           pytyliki_source_type_name_v1(
                               (pytyliki_source_type_v1)
                                   operation->result_type))) {
                return 0;
            }
            break;

        case PYTYLIKI_STATEMENT_CALL:
            if (!ir_write(writer, "  ") ||
                !emit_call(writer, function, operation) ||
                !ir_write(writer, " : unit\n")) return 0;
            break;

        case PYTYLIKI_STATEMENT_RETURN_CALL:
            (void)snprintf(result_name, sizeof(result_name),
                           "%%v%u", next_value++);
            if (operation->constant_valid != 0u) {
                if (!emit_constant(writer, operation, result_name)) return 0;
            } else if (!ir_write(writer, "  %s = ", result_name) ||
                       !emit_call(writer, function, operation) ||
                       !ir_write(writer, " : %s\n",
                           pytyliki_source_type_name_v1(
                               (pytyliki_source_type_v1)
                                   operation->result_type))) {
                return 0;
            }
            if (!ir_write(writer, "  ret %s\n", result_name)) return 0;
            break;

        case PYTYLIKI_STATEMENT_RETURN_VALUE:
            if (!ir_write(writer, "  ret ") ||
                !emit_value(writer, function, &operation->arguments[0]) ||
                !ir_write(writer, "\n")) return 0;
            break;

        case PYTYLIKI_STATEMENT_RETURN_UNIT:
            if (!ir_write(writer, "  ret unit\n")) return 0;
            break;

        default:
            return 0;
        }
    }
    return ir_write(writer, "}\n");
}

static int has_terminator(const char *value, size_t capacity) {
    return value != NULL && memchr(value, '\0', capacity) != NULL;
}

static int valid_source_type(uint32_t type) {
    return type >= (uint32_t)PYTYLIKI_TYPE_UNIT &&
           type <= (uint32_t)PYTYLIKI_TYPE_CONST_BYTES;
}

static int valid_module_shape(const pytyliki_source_module_v1 *module) {
    uint32_t function_index;
    uint32_t operation_total = 0u;

    if (module->abi_version != PYTYLIKI_SOURCE_ABI_V1 ||
        module->struct_size != (uint32_t)sizeof(*module) ||
        module->function_count == 0u ||
        module->function_count > PYTYLIKI_SOURCE_MAX_FUNCTIONS ||
        !has_terminator(module->module_name, sizeof(module->module_name)) ||
        module->module_name[0] == '\0' ||
        !has_terminator(module->target, sizeof(module->target)) ||
        module->target[0] == '\0') {
        return 0;
    }

    for (function_index = 0u;
         function_index < module->function_count; ++function_index) {
        const pytyliki_source_function_v1 *function =
            &module->functions[function_index];
        uint32_t index;

        if (!has_terminator(function->name, sizeof(function->name)) ||
            function->name[0] == '\0' ||
            !valid_source_type(function->return_type) ||
            function->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
            function->local_count > PYTYLIKI_SOURCE_MAX_LOCALS ||
            function->operation_count > PYTYLIKI_SOURCE_MAX_OPERATIONS ||
            operation_total > UINT32_MAX - function->operation_count) {
            return 0;
        }
        operation_total += function->operation_count;

        for (index = 0u; index < function->parameter_count; ++index) {
            const pytyliki_source_parameter_v1 *parameter =
                &function->parameters[index];
            if (!has_terminator(parameter->name, sizeof(parameter->name)) ||
                parameter->name[0] == '\0' ||
                !valid_source_type(parameter->type)) return 0;
        }
        for (index = 0u; index < function->local_count; ++index) {
            const pytyliki_source_parameter_v1 *local =
                &function->locals[index];
            if (!has_terminator(local->name, sizeof(local->name)) ||
                local->name[0] == '\0' ||
                !valid_source_type(local->type)) return 0;
        }
        for (index = 0u; index < function->operation_count; ++index) {
            const pytyliki_source_operation_v1 *operation =
                &function->operations[index];
            uint32_t argument_index;
            if (operation->argument_count > PYTYLIKI_SOURCE_MAX_ARGUMENTS ||
                operation->generated_length >
                    PYTYLIKI_SOURCE_MAX_GENERATED_BYTES) return 0;
            if (operation->statement_kind == PYTYLIKI_STATEMENT_CALL ||
                operation->statement_kind == PYTYLIKI_STATEMENT_BIND ||
                operation->statement_kind == PYTYLIKI_STATEMENT_RETURN_CALL) {
                if (!has_terminator(operation->callee,
                                    sizeof(operation->callee)) ||
                    operation->callee[0] == '\0') return 0;
                if (operation->statement_kind == PYTYLIKI_STATEMENT_BIND &&
                    (!has_terminator(operation->binding_name,
                                     sizeof(operation->binding_name)) ||
                     operation->binding_name[0] == '\0' ||
                     !valid_source_type(operation->result_type))) return 0;
                if (operation->statement_kind ==
                        PYTYLIKI_STATEMENT_RETURN_CALL &&
                    !valid_source_type(operation->result_type)) return 0;
            }
            for (argument_index = 0u;
                 argument_index < operation->argument_count; ++argument_index) {
                const pytyliki_source_value_v1 *value =
                    &operation->arguments[argument_index];
                if (value->kind == PYTYLIKI_VALUE_INVALID ||
                    value->kind > PYTYLIKI_VALUE_MEMORY_ORDER ||
                    !has_terminator(value->text, sizeof(value->text))) return 0;
            }
        }
    }
    return operation_total == module->operation_count;
}

pytyliki_ir_status_v1 pytyliki_ir_emit_v1(
    const pytyliki_source_module_v1 *module,
    char *output,
    size_t output_capacity,
    pytyliki_ir_report_v1 *report) {
    ir_writer writer;
    uint32_t index;

    if (report == NULL) return PYTYLIKI_IR_INVALID_ARGUMENT;
    memset(report, 0, sizeof(*report));
    report->struct_size = (uint32_t)sizeof(*report);

    if (module == NULL || output == NULL || output_capacity == 0u) {
        report->status = PYTYLIKI_IR_INVALID_ARGUMENT;
        (void)snprintf(report->message, sizeof(report->message),
                       "module, output and non-zero capacity are required");
        return PYTYLIKI_IR_INVALID_ARGUMENT;
    }
    if (!valid_module_shape(module)) {
        report->status = PYTYLIKI_IR_INVALID_MODULE;
        (void)snprintf(report->message, sizeof(report->message),
                       "module does not match the validated Pytyliki Core v1 ABI");
        return PYTYLIKI_IR_INVALID_MODULE;
    }

    output[0] = '\0';
    writer.output = output;
    writer.capacity = output_capacity;
    writer.used = 0u;
    writer.report = report;
    writer.status = PYTYLIKI_IR_OK;

    if (!ir_write(&writer,
            "; Pytyliki typed SSA IR v1\n"
            "module %s\n"
            "target %s\n"
            "abi target-default\n",
            module->module_name, module->target)) {
        report->status = (uint32_t)writer.status;
        return writer.status;
    }

    for (index = 0u; index < module->function_count; ++index) {
        if (!emit_function(&writer, &module->functions[index], index)) {
            if (writer.status == PYTYLIKI_IR_OK) {
                writer.status = PYTYLIKI_IR_INVALID_MODULE;
                (void)snprintf(report->message, sizeof(report->message),
                               "validated module contains an unsupported IR operation");
            }
            report->status = (uint32_t)writer.status;
            report->bytes_written = writer.used;
            return writer.status;
        }
    }

    report->status = PYTYLIKI_IR_OK;
    report->bytes_written = writer.used;
    report->function_index = 0u;
    report->operation_index = 0u;
    return PYTYLIKI_IR_OK;
}

const char *pytyliki_ir_status_code_v1(pytyliki_ir_status_v1 status) {
    static const char *const codes[] = {
        "PYT-IR-0000", "PYT-IR-E0001", "PYT-IR-E0002", "PYT-IR-E0003"
    };
    return (unsigned)status < (sizeof(codes) / sizeof(codes[0]))
        ? codes[(unsigned)status] : "PYT-IR-UNKNOWN";
}
