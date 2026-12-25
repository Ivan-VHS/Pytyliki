#include "pytyliki_dabi64_codegen.h"

#include "kremniy_elf64.h"
#include "kremniy_x86_64.h"

#include <stdio.h>
#include <string.h>

/* Duck include/duckos/abi/dabi64.h: fixed DABI64 v1 frame/value layout. */
enum {
    DABI64_ARGUMENTS_POINTER_OFFSET = 32,
    DABI64_ARGUMENT_VALUE_BYTES = 16,
    DABI64_VALUE_PAYLOAD_OFFSET = 0,
    DABI64_VALUE_KIND_OFFSET = 8,
    DABI64_VALUE_FLAGS_OFFSET = 12,
    DABI64_VALUE_KIND_I64 = 1,
    DABI64_X86_RAX = 0,
    DABI64_X86_R10 = 10,
    DABI64_X86_R11 = 11
};

static pytyliki_dabi64_codegen_status_v1 fail(
    pytyliki_dabi64_codegen_report_v1 *report,
    pytyliki_dabi64_codegen_status_v1 status,
    uint32_t function_index,
    const char *message) {
    if (report != NULL) {
        report->status = (uint32_t)status;
        report->function_index = function_index;
        (void)snprintf(report->message, sizeof(report->message), "%s", message);
    }
    return status;
}

static const pytyliki_source_function_v1 *find_function(
    const pytyliki_source_module_v1 *module,
    const char *name,
    uint32_t *index_out) {
    uint32_t index;
    for (index = 0u; index < module->function_count; ++index) {
        if (strcmp(module->functions[index].name, name) == 0) {
            if (index_out != NULL) *index_out = index;
            return &module->functions[index];
        }
    }
    return NULL;
}

static int parameter_index(
    const pytyliki_source_function_v1 *function,
    const char *name,
    uint32_t *index_out) {
    uint32_t index;
    for (index = 0u; index < function->parameter_count; ++index) {
        if (strcmp(function->parameters[index].name, name) == 0) {
            *index_out = index;
            return 1;
        }
    }
    return 0;
}

static int supported_identity_function(
    const pytyliki_source_function_v1 *function,
    uint32_t *returned_parameter) {
    uint32_t index;
    const pytyliki_source_operation_v1 *return_op;

    if (function == NULL || returned_parameter == NULL ||
        function->is_comptime != 0u || function->effects != 0u ||
        function->return_type != PYTYLIKI_TYPE_I64 ||
        function->parameter_count == 0u ||
        function->parameter_count > PYTYLIKI_SOURCE_MAX_PARAMETERS ||
        function->local_count != 0u || function->operation_count != 1u) {
        return 0;
    }

    for (index = 0u; index < function->parameter_count; ++index) {
        if (function->parameters[index].type != PYTYLIKI_TYPE_I64) return 0;
    }

    return_op = &function->operations[0];
    if (return_op->statement_kind != PYTYLIKI_STATEMENT_RETURN_VALUE ||
        return_op->argument_count != 1u ||
        return_op->arguments[0].kind != PYTYLIKI_VALUE_VARIABLE ||
        return_op->arguments[0].type != PYTYLIKI_TYPE_I64 ||
        !parameter_index(function, return_op->arguments[0].text,
                         returned_parameter)) {
        return 0;
    }
    return 1;
}

pytyliki_dabi64_codegen_status_v1 pytyliki_dabi64_codegen_object_v1(
    const pytyliki_source_module_v1 *module,
    const char *function_name,
    uint8_t *output,
    size_t output_capacity,
    size_t *written,
    pytyliki_dabi64_codegen_report_v1 *report) {
    kremniy_x86_64_instruction instructions[7];
    kremniy_x86_64_code code;
    const pytyliki_source_function_v1 *function;
    pytyliki_dabi64_codegen_status_v1 status;
    kremniy_x86_64_status encode_status;
    kremniy_elf64_status object_status;
    uint32_t function_index = 0u;
    uint32_t argument_index = 0u;
    int64_t argument_offset;

    if (written != NULL) *written = 0u;
    if (report != NULL) {
        memset(report, 0, sizeof(*report));
        report->struct_size = (uint32_t)sizeof(*report);
    }
    if (module == NULL || function_name == NULL || function_name[0] == '\0' ||
        output == NULL || written == NULL || report == NULL ||
        module->abi_version != PYTYLIKI_SOURCE_ABI_V1 ||
        module->function_count == 0u ||
        module->function_count > PYTYLIKI_SOURCE_MAX_FUNCTIONS) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_INVALID_ARGUMENT,
                    0u, "valid parsed module, function name and output buffers are required");
    }

    function = find_function(module, function_name, &function_index);
    if (function == NULL) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_FUNCTION_NOT_FOUND,
                    0u, "requested function does not exist in the parsed module");
    }
    if (!supported_identity_function(function, &argument_index)) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_UNSUPPORTED_FUNCTION,
                    function_index,
                    "v1 backend supports only pure i64 functions returning one i64 parameter");
    }

    argument_offset = (int64_t)DABI64_ARGUMENTS_POINTER_OFFSET +
                      ((int64_t)argument_index * DABI64_ARGUMENT_VALUE_BYTES);
    if (argument_offset > INT32_MAX) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_UNSUPPORTED_FUNCTION,
                    function_index, "DABI64 argument offset exceeds disp32");
    }

    instructions[0] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_MEM_DISP32,
        DABI64_X86_RAX, DABI64_X86_R10,
        DABI64_ARGUMENTS_POINTER_OFFSET
    };
    instructions[1] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_MEM_DISP32,
        DABI64_X86_RAX, DABI64_X86_RAX,
        (int64_t)argument_index * DABI64_ARGUMENT_VALUE_BYTES +
            DABI64_VALUE_PAYLOAD_OFFSET
    };
    instructions[2] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_MEM_REG_DISP32,
        DABI64_X86_R11, DABI64_X86_RAX,
        DABI64_VALUE_PAYLOAD_OFFSET
    };
    instructions[3] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_MEM_IMM32_DISP32,
        DABI64_X86_R11, 0u,
        DABI64_VALUE_KIND_OFFSET
    };
    instructions[4] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_MEM_IMM32_DISP32,
        DABI64_X86_R11, 0u,
        DABI64_VALUE_FLAGS_OFFSET
    };
    instructions[5] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_XOR_REG_REG,
        DABI64_X86_RAX, DABI64_X86_RAX, 0
    };
    instructions[6] = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_RET, 0u, 0u, 0
    };

    /* Patch the I64 tag immediate into the fourth instruction. */
    instructions[3].immediate = DABI64_VALUE_KIND_I64;

    encode_status = kremniy_x86_64_encode(
        instructions, sizeof(instructions) / sizeof(instructions[0]), &code);
    if (encode_status != KREMNIY_X86_64_OK) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_ENCODER_FAILED,
                    function_index, kremniy_x86_64_status_code(encode_status));
    }

    object_status = kremniy_emit_dabi64_x86_64_elf64_object(
        output, output_capacity, code.bytes, code.size,
        function->name, strlen(function->name), written);
    if (object_status != KREMNIY_ELF64_OK) {
        return fail(report, PYTYLIKI_DABI64_CODEGEN_OBJECT_FAILED,
                    function_index, kremniy_elf64_status_code(object_status));
    }

    report->status = (uint32_t)PYTYLIKI_DABI64_CODEGEN_OK;
    report->function_index = function_index;
    (void)snprintf(report->message, sizeof(report->message),
                   "DABI64 ELF64 object emitted; caller must validate the frame before entry");
    return PYTYLIKI_DABI64_CODEGEN_OK;
}

const char *pytyliki_dabi64_codegen_status_code_v1(
    pytyliki_dabi64_codegen_status_v1 status) {
    static const char *const codes[] = {
        "PYT-DABI64-CG-0000",
        "PYT-DABI64-CG-0001",
        "PYT-DABI64-CG-0002",
        "PYT-DABI64-CG-0003",
        "PYT-DABI64-CG-0004",
        "PYT-DABI64-CG-0005"
    };
    return (unsigned)status < (sizeof(codes) / sizeof(codes[0]))
        ? codes[(unsigned)status] : "PYT-DABI64-CG-UNKNOWN";
}
