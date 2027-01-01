#ifndef PYTYLIKI_KREMNIY_X86_64_H
#define PYTYLIKI_KREMNIY_X86_64_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define KREMNIY_X86_64_MAX_INSTRUCTIONS 256u
#define KREMNIY_X86_64_MAX_CODE_BYTES 4096u
typedef enum {
    KREMNIY_X86_64_OK = 0, KREMNIY_X86_64_INVALID_ARGUMENT = 1,
    KREMNIY_X86_64_LIMIT_EXCEEDED = 2, KREMNIY_X86_64_INVALID_REGISTER = 3,
    KREMNIY_X86_64_IMMEDIATE_RANGE = 4, KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION = 5
} kremniy_x86_64_status;
typedef enum {
    KREMNIY_X86_64_NOP = 0, KREMNIY_X86_64_RET, KREMNIY_X86_64_SYSCALL,
    KREMNIY_X86_64_INT3, KREMNIY_X86_64_LEAVE, KREMNIY_X86_64_PUSH_REG,
    KREMNIY_X86_64_POP_REG, KREMNIY_X86_64_MOV_REG_IMM64,
    KREMNIY_X86_64_MOV_REG_REG, KREMNIY_X86_64_XOR_REG_REG,
    KREMNIY_X86_64_ADD_REG_REG, KREMNIY_X86_64_SUB_REG_REG,
    KREMNIY_X86_64_CMP_REG_REG, KREMNIY_X86_64_TEST_REG_REG,
    KREMNIY_X86_64_ADD_REG_IMM32, KREMNIY_X86_64_SUB_REG_IMM32,
    KREMNIY_X86_64_JMP_REG, KREMNIY_X86_64_CALL_REG,
    KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32,
    KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG,
    KREMNIY_X86_64_LEA_REG_BASE_DISP32,
    KREMNIY_X86_64_MOV_REG_RIP_DISP32, KREMNIY_X86_64_LEA_REG_RIP_DISP32,
    KREMNIY_X86_64_JMP_REL32, KREMNIY_X86_64_CALL_REL32,
    KREMNIY_X86_64_JZ_REL32, KREMNIY_X86_64_JNZ_REL32
} kremniy_x86_64_opcode;
/* Register ids are architectural GPR encodings RAX=0 through R15=15.
   For register operations, destination is r/m and source is reg. For memory
   operations, destination is the data register and source is the base.
   RIP-relative and branch displacements are relative to instruction end. */
typedef struct {
    kremniy_x86_64_opcode opcode;
    uint8_t destination;
    uint8_t source;
    int64_t immediate;
} kremniy_x86_64_instruction;
/* Caller-owned bounded output. Encoding allocates no memory and never executes bytes. */
typedef struct {
    size_t size;
    uint8_t bytes[KREMNIY_X86_64_MAX_CODE_BYTES];
} kremniy_x86_64_code;
kremniy_x86_64_status kremniy_x86_64_encode(
    const kremniy_x86_64_instruction *instructions,
    size_t instruction_count, kremniy_x86_64_code *output);
const char *kremniy_x86_64_status_code(kremniy_x86_64_status status);
#ifdef __cplusplus
}
#endif
#endif
