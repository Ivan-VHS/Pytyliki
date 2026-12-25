#include "pytyliki_dabi64.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DABI64_MAGIC UINT32_C(0x49424144)
#define DABI64_NOTE_TYPE UINT32_C(0x44414249)
#define DABI64_MAJOR 1u
#define DABI64_MINOR 0u
#define DABI64_FRAME_BYTES 48u
#define DABI64_VALUE_I64 1u
#define DABI64_STATUS_INVALID_POINTER 1u
#define DABI64_STATUS_BAD_MAGIC 2u
#define DABI64_STATUS_VERSION_MISMATCH 3u
#define DABI64_STATUS_BAD_FRAME_SIZE 4u
#define DABI64_STATUS_BAD_ALIGNMENT 5u
#define DABI64_STATUS_INVALID_FLAGS 7u
#define DABI64_STATUS_ARITHMETIC_OVERFLOW 16u
#define DABI64_STATUS_DIVISION_BY_ZERO 17u
#define DABI64_STATUS_BAD_ARGUMENT_LAYOUT 18u

static pytyliki_dabi64_status_v1 backend_fail(
    pytyliki_dabi64_report_v1 *report,
    pytyliki_dabi64_status_v1 status,
    uint32_t function_index,
    uint32_t instruction_index,
    const char *message) {
    if (report != NULL) {
        report->status = (uint32_t)status;
        report->function_index = function_index;
        report->instruction_index = instruction_index;
        (void)snprintf(report->message, sizeof(report->message), "%s", message);
    }
    return status;
}

static int symbol_text(const char *module_name, const char *function_name,
                       char *output, size_t capacity) {
    size_t used = 0u;
    size_t index;
    static const char prefix[] = "pytyliki_";
    if (module_name == NULL || function_name == NULL ||
        output == NULL || capacity < sizeof(prefix)) return 0;
    memcpy(output, prefix, sizeof(prefix) - 1u);
    used = sizeof(prefix) - 1u;
    for (index = 0u; module_name[index] != '\0'; ++index) {
        const unsigned char value = (unsigned char)module_name[index];
        char emitted;
        if ((value >= 'a' && value <= 'z') ||
            (value >= 'A' && value <= 'Z') ||
            (value >= '0' && value <= '9') || value == '_') {
            emitted = (char)value;
        } else if (value == '.') {
            emitted = '_';
        } else {
            return 0;
        }
        if (used + 1u >= capacity) return 0;
        output[used++] = emitted;
    }
    if (used + 1u >= capacity) return 0;
    output[used++] = '_';
    for (index = 0u; function_name[index] != '\0'; ++index) {
        const unsigned char value = (unsigned char)function_name[index];
        if (!((value >= 'a' && value <= 'z') ||
              (value >= 'A' && value <= 'Z') ||
              (value >= '0' && value <= '9') || value == '_')) return 0;
        if (used + 1u >= capacity) return 0;
        output[used++] = (char)value;
    }
    if (used == sizeof(prefix) - 1u || used + 1u > capacity) return 0;
    output[used] = '\0';
    return 1;
}

static int backend_function_supported(
    const pytyliki_tir_function_v1 *function,
    uint32_t function_index,
    pytyliki_dabi64_report_v1 *report) {
    uint32_t instruction_index;
    if (function->is_comptime != 0u || function->effects != 0u ||
        (function->return_type != PYTYLIKI_TYPE_I64 &&
         function->return_type != PYTYLIKI_TYPE_UNIT)) {
        (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                           function_index, 0u,
                           "DABI64 v1 backend currently accepts pure i64 or unit functions");
        return 0;
    }
    for (instruction_index = 0u; instruction_index < function->parameter_count;
         ++instruction_index) {
        if (function->parameter_types[instruction_index] != PYTYLIKI_TYPE_I64) {
            (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                               function_index, instruction_index,
                               "DABI64 v1 backend accepts only i64 parameters");
            return 0;
        }
    }
    for (instruction_index = 0u; instruction_index < function->local_count;
         ++instruction_index) {
        if (function->local_types[instruction_index] != PYTYLIKI_TYPE_I64) {
            (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                               function_index, instruction_index,
                               "DABI64 v1 backend accepts only i64 local slots");
            return 0;
        }
    }
    if (function->parameter_count > 12u) {
        (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                           function_index, 0u,
                           "function parameter count exceeds the source ABI limit");
        return 0;
    }
    for (instruction_index = 0u; instruction_index < function->instruction_count;
         ++instruction_index) {
        const pytyliki_tir_instruction_v1 *instruction =
            &function->instructions[instruction_index];
        if (instruction->opcode == PYTYLIKI_TIR_OP_INTRINSIC) {
            if (instruction->intrinsic_id < PYTYLIKI_INTRINSIC_I64_ADD ||
                instruction->intrinsic_id > PYTYLIKI_INTRINSIC_I64_DIV ||
                instruction->operand_count != 2u ||
                instruction->result_type != PYTYLIKI_TYPE_I64 ||
                instruction->operands[0].kind != PYTYLIKI_TIR_OPERAND_SLOT ||
                instruction->operands[1].kind != PYTYLIKI_TIR_OPERAND_SLOT ||
                instruction->operands[0].type != PYTYLIKI_TYPE_I64 ||
                instruction->operands[1].type != PYTYLIKI_TYPE_I64 ||
                (instruction->result_slot == PYTYLIKI_TIR_NO_SLOT &&
                 (instruction->flags & PYTYLIKI_TIR_FLAG_RETURN_RESULT) == 0u)) {
                (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                                   function_index, instruction_index,
                                   "unsupported intrinsic or operand shape for DABI64 v1");
                return 0;
            }
        } else if (instruction->opcode == PYTYLIKI_TIR_OP_RETURN_VALUE) {
            if (instruction->operand_count != 1u ||
                instruction->operands[0].kind != PYTYLIKI_TIR_OPERAND_SLOT ||
                instruction->operands[0].type != PYTYLIKI_TYPE_I64 ||
                function->return_type != PYTYLIKI_TYPE_I64) {
                (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                                   function_index, instruction_index,
                                   "DABI64 value return must reference an i64 slot");
                return 0;
            }
        } else if (instruction->opcode == PYTYLIKI_TIR_OP_RETURN_UNIT) {
            if (function->return_type != PYTYLIKI_TYPE_UNIT) {
                (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                                   function_index, instruction_index,
                                   "unit return does not match the function signature");
                return 0;
            }
        } else {
            (void)backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                               function_index, instruction_index,
                               "DABI64 v1 does not lower function calls in this revision");
            return 0;
        }
    }
    return 1;
}

static int emit_note(FILE *output) {
    return fprintf(output,
        "    .section .note.duckos.abi,\"a\",@note\n"
        ".balign 4\n"
        ".long 7\n"
        ".long 16\n"
        ".long 0x%08x\n"
        ".asciz \"DUCKOS\"\n"
        ".balign 4\n"
        ".long %u\n"
        ".long %u\n"
        ".long 1\n"
        ".long 0\n"
        ".balign 4\n",
        DABI64_NOTE_TYPE, DABI64_MAJOR, DABI64_MINOR) >= 0;
}

static int emit_function(FILE *output,
                         const pytyliki_tir_function_v1 *function,
                         const char *symbol,
                         uint32_t function_index) {
    const size_t first_slot_offset = 24u;
    const size_t temporary_offset =
        first_slot_offset + ((size_t)function->slot_count * 8u);
    const size_t required_stack = temporary_offset + 8u;
    const size_t stack_bytes = (required_stack + 15u) & ~(size_t)15u;
    uint32_t instruction_index;
    int return_is_unit = function->return_type == PYTYLIKI_TYPE_UNIT;
    size_t return_offset = temporary_offset;

    if (fprintf(output,
        "\n.text\n.p2align 4\n.globl %s\n.type %s, @function\n%s:\n"
        "    pushq %%rbp\n"
        "    movq %%rsp, %%rbp\n"
        "    subq $%zu, %%rsp\n"
        "    testq %%r10, %%r10\n"
        "    je .Lpy_f%u_bad_pointer\n"
        "    testq %%r11, %%r11\n"
        "    je .Lpy_f%u_bad_pointer\n"
        "    testq $15, %%r10\n"
        "    jne .Lpy_f%u_bad_alignment\n"
        "    testq $15, %%r11\n"
        "    jne .Lpy_f%u_bad_alignment\n"
        "    movq %%r10, -8(%%rbp)\n"
        "    movq %%r11, -16(%%rbp)\n"
        "    cmpl $0x%08x, 0(%%r10)\n"
        "    jne .Lpy_f%u_bad_magic\n"
        "    cmpw $%u, 4(%%r10)\n"
        "    jne .Lpy_f%u_bad_version\n"
        "    cmpw $%u, 6(%%r10)\n"
        "    jne .Lpy_f%u_bad_version\n"
        "    cmpl $%u, 8(%%r10)\n"
        "    jne .Lpy_f%u_bad_frame_size\n"
        "    cmpl $%u, 12(%%r10)\n"
        "    jne .Lpy_f%u_bad_arguments\n"
        "    cmpl $0, 16(%%r10)\n"
        "    jne .Lpy_f%u_bad_arguments\n"
        "    cmpl $0, 20(%%r10)\n"
        "    jne .Lpy_f%u_bad_flags\n"
        "    cmpl $0, 24(%%r10)\n"
        "    jne .Lpy_f%u_bad_flags\n"
        "    cmpl $0, 28(%%r10)\n"
        "    jne .Lpy_f%u_bad_flags\n"
        "    cmpq $0, 40(%%r10)\n"
        "    jne .Lpy_f%u_bad_arguments\n",
        symbol, symbol, symbol, stack_bytes,
        function_index, function_index, function_index, function_index,
        DABI64_MAGIC, function_index, DABI64_MAJOR, function_index,
        DABI64_MINOR, function_index, DABI64_FRAME_BYTES, function_index,
        function->parameter_count, function_index, function_index,
        function_index, function_index, function_index, function_index) < 0) return 0;

    if (function->parameter_count == 0u) {
        if (fprintf(output,
            "    cmpq $0, 32(%%r10)\n"
            "    jne .Lpy_f%u_bad_arguments\n",
            function_index) < 0) return 0;
    } else {
        if (fprintf(output,
            "    movq 32(%%r10), %%rax\n"
            "    testq %%rax, %%rax\n"
            "    je .Lpy_f%u_bad_arguments\n"
            "    testq $15, %%rax\n"
            "    jne .Lpy_f%u_bad_alignment\n",
            function_index, function_index) < 0) return 0;
        for (instruction_index = 0u;
             instruction_index < function->parameter_count;
             ++instruction_index) {
            const size_t value_offset = (size_t)instruction_index * 16u;
            const size_t slot_offset = first_slot_offset +
                                       ((size_t)instruction_index * 8u);
            if (fprintf(output,
                "    cmpl $%u, %zu(%%rax)\n"
                "    jne .Lpy_f%u_bad_arguments\n"
                "    cmpl $0, %zu(%%rax)\n"
                "    jne .Lpy_f%u_bad_arguments\n"
                "    movq %zu(%%rax), %%rcx\n"
                "    movq %%rcx, -%zu(%%rbp)\n",
                DABI64_VALUE_I64, value_offset + 8u, function_index,
                value_offset + 12u, function_index,
                value_offset, slot_offset) < 0) return 0;
        }
    }

    for (instruction_index = 0u;
         instruction_index < function->instruction_count;
         ++instruction_index) {
        const pytyliki_tir_instruction_v1 *instruction =
            &function->instructions[instruction_index];
        if (instruction->opcode == PYTYLIKI_TIR_OP_INTRINSIC) {
            const size_t left_offset = first_slot_offset +
                ((size_t)instruction->operands[0].slot * 8u);
            const size_t right_offset = first_slot_offset +
                ((size_t)instruction->operands[1].slot * 8u);
            const size_t output_offset =
                instruction->result_slot == PYTYLIKI_TIR_NO_SLOT
                    ? temporary_offset
                    : first_slot_offset + ((size_t)instruction->result_slot * 8u);
            if (instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_ADD ||
                instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_SUB ||
                instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_MUL) {
                const char *operation =
                    instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_ADD ? "addq" :
                    instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_SUB ? "subq" :
                    "imulq";
                if (fprintf(output,
                    "    movq -%zu(%%rbp), %%rax\n"
                    "    %s -%zu(%%rbp), %%rax\n"
                    "    jo .Lpy_f%u_overflow\n"
                    "    movq %%rax, -%zu(%%rbp)\n",
                    left_offset, operation, right_offset, function_index,
                    output_offset) < 0) return 0;
            } else if (instruction->intrinsic_id == PYTYLIKI_INTRINSIC_I64_DIV) {
                if (fprintf(output,
                    "    movq -%zu(%%rbp), %%rcx\n"
                    "    testq %%rcx, %%rcx\n"
                    "    je .Lpy_f%u_divzero\n"
                    "    movq -%zu(%%rbp), %%rax\n"
                    "    cmpq $-1, %%rcx\n"
                    "    jne .Lpy_f%u_div_ready_%u\n"
                    "    movabsq $-9223372036854775808, %%rdx\n"
                    "    cmpq %%rdx, %%rax\n"
                    "    je .Lpy_f%u_overflow\n"
                    ".Lpy_f%u_div_ready_%u:\n"
                    "    cqto\n"
                    "    idivq %%rcx\n"
                    "    movq %%rax, -%zu(%%rbp)\n",
                    right_offset, function_index, left_offset,
                    function_index, instruction_index, function_index,
                    function_index, instruction_index, output_offset) < 0) return 0;
            } else {
                return 0;
            }
            if ((instruction->flags & PYTYLIKI_TIR_FLAG_RETURN_RESULT) != 0u)
                return_offset = output_offset;
        } else if (instruction->opcode == PYTYLIKI_TIR_OP_RETURN_VALUE) {
            return_offset = first_slot_offset +
                ((size_t)instruction->operands[0].slot * 8u);
        }
    }

    if (fprintf(output,
        "    movq -16(%%rbp), %%r11\n") < 0) return 0;
    if (return_is_unit) {
        if (fprintf(output,
            "    movq $0, 0(%%r11)\n"
            "    movl $0, 8(%%r11)\n"
            "    movl $0, 12(%%r11)\n") < 0) return 0;
    } else {
        if (fprintf(output,
            "    movq -%zu(%%rbp), %%rax\n"
            "    movq %%rax, 0(%%r11)\n"
            "    movl $%u, 8(%%r11)\n"
            "    movl $0, 12(%%r11)\n",
            return_offset, DABI64_VALUE_I64) < 0) return 0;
    }
    if (fprintf(output,
        "    xorl %%eax, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_overflow:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_divzero:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_pointer:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_alignment:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_magic:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_version:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_frame_size:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_flags:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".Lpy_f%u_bad_arguments:\n"
        "    movl $%u, %%eax\n"
        "    leave\n"
        "    ret\n"
        ".size %s, .-%s\n"
        ".section .note.GNU-stack,\"\",@progbits\n",
        function_index, DABI64_STATUS_ARITHMETIC_OVERFLOW,
        function_index, DABI64_STATUS_DIVISION_BY_ZERO,
        function_index, DABI64_STATUS_INVALID_POINTER,
        function_index, DABI64_STATUS_BAD_ALIGNMENT,
        function_index, DABI64_STATUS_BAD_MAGIC,
        function_index, DABI64_STATUS_VERSION_MISMATCH,
        function_index, DABI64_STATUS_BAD_FRAME_SIZE,
        function_index, DABI64_STATUS_INVALID_FLAGS,
        function_index, DABI64_STATUS_BAD_ARGUMENT_LAYOUT,
        symbol, symbol) < 0) return 0;
    return !ferror(output);
}

pytyliki_dabi64_status_v1 pytyliki_dabi64_emit_asm_v1(
    const pytyliki_tir_module_v1 *module,
    FILE *output,
    pytyliki_dabi64_report_v1 *report) {
    pytyliki_tir_report_v1 ir_report;
    pytyliki_tir_status_v1 ir_status;
    uint32_t function_index;
    if (report != NULL) {
        memset(report, 0, sizeof(*report));
        report->struct_size = (uint32_t)sizeof(*report);
    }
    if (module == NULL || output == NULL || report == NULL)
        return PYTYLIKI_DABI64_INVALID_ARGUMENT;
    ir_status = pytyliki_tir_verify_v1(module, &ir_report);
    if (ir_status != PYTYLIKI_TIR_OK) {
        return backend_fail(report, PYTYLIKI_DABI64_UNSUPPORTED_IR,
                            ir_report.function_index, ir_report.instruction_index,
                            ir_report.message);
    }
    for (function_index = 0u; function_index < module->function_count;
         ++function_index) {
        if (!backend_function_supported(&module->functions[function_index],
                                        function_index, report)) {
            return (pytyliki_dabi64_status_v1)report->status;
        }
    }
    if (!emit_note(output)) {
        return backend_fail(report, PYTYLIKI_DABI64_IO_ERROR, 0u, 0u,
                            "failed to emit the DABI64 ABI note");
    }
    for (function_index = 0u; function_index < module->function_count;
         ++function_index) {
        char symbol[PYTYLIKI_SOURCE_PATH_CAP + PYTYLIKI_SOURCE_NAME_CAP + 16u];
        if (!symbol_text(module->module_name, module->functions[function_index].name,
                         symbol, sizeof(symbol))) {
            return backend_fail(report, PYTYLIKI_DABI64_INVALID_SYMBOL,
                                function_index, 0u,
                                "module or function name cannot be represented as an ELF symbol");
        }
        if (!emit_function(output, &module->functions[function_index],
                           symbol, function_index)) {
            return backend_fail(report, PYTYLIKI_DABI64_IO_ERROR,
                                function_index, 0u,
                                "failed to emit DABI64 assembly");
        }
    }
    if (ferror(output)) {
        return backend_fail(report, PYTYLIKI_DABI64_IO_ERROR, 0u, 0u,
                            "DABI64 assembly output stream reported an error");
    }
    report->status = PYTYLIKI_DABI64_OK;
    return PYTYLIKI_DABI64_OK;
}

const char *pytyliki_dabi64_status_name_v1(
    pytyliki_dabi64_status_v1 status) {
    static const char *const names[] = {
        "ok", "invalid argument", "unsupported typed IR",
        "invalid ELF symbol", "assembly output error"
    };
    return (unsigned)status < sizeof(names) / sizeof(names[0])
        ? names[(unsigned)status] : "unknown DABI64 backend status";
}
