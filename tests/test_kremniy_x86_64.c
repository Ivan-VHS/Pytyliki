#include "kremniy_x86_64.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>


static void test_memory_and_relative_encoding(void) {
    const kremniy_x86_64_instruction program[] = {
        {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 0u, 5u, 8},
        {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 9u, 12u, -16},
        {KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG, 10u, 13u, 256},
        {KREMNIY_X86_64_LEA_REG_BASE_DISP32, 8u, 4u, 32},
        {KREMNIY_X86_64_MOV_REG_RIP_DISP32, 11u, 0u, -4},
        {KREMNIY_X86_64_LEA_REG_RIP_DISP32, 0u, 0u, INT32_MAX},
        {KREMNIY_X86_64_JMP_REL32, 0u, 0u, -5},
        {KREMNIY_X86_64_CALL_REL32, 0u, 0u, 16},
        {KREMNIY_X86_64_JZ_REL32, 0u, 0u, -128},
        {KREMNIY_X86_64_JNZ_REL32, 0u, 0u, 127}
    };
    const uint8_t expected[] = {
        0x48, 0x8B, 0x85, 0x08, 0x00, 0x00, 0x00,
        0x4D, 0x8B, 0x8C, 0x24, 0xF0, 0xFF, 0xFF, 0xFF,
        0x4D, 0x89, 0x95, 0x00, 0x01, 0x00, 0x00,
        0x4C, 0x8D, 0x84, 0x24, 0x20, 0x00, 0x00, 0x00,
        0x4C, 0x8B, 0x1D, 0xFC, 0xFF, 0xFF, 0xFF,
        0x48, 0x8D, 0x05, 0xFF, 0xFF, 0xFF, 0x7F,
        0xE9, 0xFB, 0xFF, 0xFF, 0xFF,
        0xE8, 0x10, 0x00, 0x00, 0x00,
        0x0F, 0x84, 0x80, 0xFF, 0xFF, 0xFF,
        0x0F, 0x85, 0x7F, 0x00, 0x00, 0x00
    };
    kremniy_x86_64_code code;

    assert(kremniy_x86_64_encode(program,
        sizeof(program) / sizeof(program[0]), &code) == KREMNIY_X86_64_OK);
    assert(code.size == sizeof(expected));
    assert(memcmp(code.bytes, expected, sizeof(expected)) == 0);
}

static void test_invalid_inputs_preserve_output(void) {
    kremniy_x86_64_code code;
    kremniy_x86_64_code before;
    kremniy_x86_64_instruction invalid;

    memset(&code, 0xA5, sizeof(code));
    before = code;
    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 0u, 16u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_REGISTER);
    assert(memcmp(&code, &before, sizeof(code)) == 0);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 0u, 5u,
        (int64_t)INT32_MAX + 1
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_IMMEDIATE_RANGE);
    assert(memcmp(&code, &before, sizeof(code)) == 0);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_JMP_REL32, 1u, 0u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);
    assert(memcmp(&code, &before, sizeof(code)) == 0);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_RIP_DISP32, 0u, 1u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);
    assert(memcmp(&code, &before, sizeof(code)) == 0);
}

static void test_displacement_boundaries_and_limits(void) {
    kremniy_x86_64_instruction boundary[] = {
        {KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32, 0u, 5u, INT32_MIN},
        {KREMNIY_X86_64_JZ_REL32, 0u, 0u, INT32_MAX}
    };
    kremniy_x86_64_instruction too_far = {
        KREMNIY_X86_64_CALL_REL32, 0u, 0u, (int64_t)INT32_MIN - 1
    };
    kremniy_x86_64_instruction too_many[
        KREMNIY_X86_64_MAX_INSTRUCTIONS + 1u];
    kremniy_x86_64_code code;
    size_t index;

    assert(kremniy_x86_64_encode(boundary, 2u, &code) == KREMNIY_X86_64_OK);
    assert(kremniy_x86_64_encode(&too_far, 1u, &code) ==
           KREMNIY_X86_64_IMMEDIATE_RANGE);
    for (index = 0u; index < KREMNIY_X86_64_MAX_INSTRUCTIONS + 1u; ++index) {
        too_many[index] = (kremniy_x86_64_instruction){
            KREMNIY_X86_64_NOP, 0u, 0u, 0
        };
    }
    assert(kremniy_x86_64_encode(too_many,
        KREMNIY_X86_64_MAX_INSTRUCTIONS + 1u, &code) ==
        KREMNIY_X86_64_LIMIT_EXCEEDED);
    assert(kremniy_x86_64_encode(NULL, 0u, &code) ==
           KREMNIY_X86_64_LIMIT_EXCEEDED);
    assert(kremniy_x86_64_encode(NULL, 1u, &code) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);
    assert(kremniy_x86_64_encode(NULL, 0u, NULL) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);
}

int main(void) {
    const kremniy_x86_64_instruction program[] = {
        {KREMNIY_X86_64_MOV_REG_IMM64, 0u, 0u, INT64_C(0x1122334455667788)},
        {KREMNIY_X86_64_MOV_REG_REG, 8u, 9u, 0},
        {KREMNIY_X86_64_XOR_REG_REG, 7u, 7u, 0},
        {KREMNIY_X86_64_ADD_REG_REG, 0u, 3u, 0},
        {KREMNIY_X86_64_SUB_REG_IMM32, 0u, 0u, 1},
        {KREMNIY_X86_64_PUSH_REG, 12u, 0u, 0},
        {KREMNIY_X86_64_POP_REG, 12u, 0u, 0},
        {KREMNIY_X86_64_CALL_REG, 0u, 0u, 0},
        {KREMNIY_X86_64_SYSCALL, 0u, 0u, 0},
        {KREMNIY_X86_64_RET, 0u, 0u, 0}
    };
    const uint8_t expected[] = {
        0x48, 0xB8, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
        0x4D, 0x89, 0xC8,
        0x48, 0x31, 0xFF,
        0x48, 0x01, 0xD8,
        0x48, 0x81, 0xE8, 0x01, 0x00, 0x00, 0x00,
        0x41, 0x54, 0x41, 0x5C,
        0xFF, 0xD0,
        0x0F, 0x05, 0xC3
    };
    kremniy_x86_64_code code;
    kremniy_x86_64_instruction invalid;

    assert(kremniy_x86_64_encode(program,
        sizeof(program) / sizeof(program[0]), &code) == KREMNIY_X86_64_OK);
    assert(code.size == sizeof(expected));
    assert(memcmp(code.bytes, expected, sizeof(expected)) == 0);
    assert(strcmp(kremniy_x86_64_status_code(KREMNIY_X86_64_OK),
                  "KREMNIY-X86-64-0000") == 0);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_MOV_REG_REG, 16u, 0u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_REGISTER);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_ADD_REG_IMM32, 0u, 0u, INT64_C(0x100000000)
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_IMMEDIATE_RANGE);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_NOP, 1u, 0u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);

    invalid = (kremniy_x86_64_instruction){
        KREMNIY_X86_64_ADD_REG_REG, 0u, 1u, 1
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_INVALID_ARGUMENT);

    invalid = (kremniy_x86_64_instruction){
        (kremniy_x86_64_opcode)255, 0u, 0u, 0
    };
    assert(kremniy_x86_64_encode(&invalid, 1u, &code) ==
           KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION);

    test_memory_and_relative_encoding();
    test_invalid_inputs_preserve_output();
    test_displacement_boundaries_and_limits();

    puts("Pytyliki KREMNIY x86-64 encoder tests passed");
    return 0;
}
