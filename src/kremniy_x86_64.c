#include "kremniy_x86_64.h"

#include <limits.h>
#include <string.h>

static int append_byte(kremniy_x86_64_code *output, uint8_t value) {
    if (output->size >= KREMNIY_X86_64_MAX_CODE_BYTES) return 0;
    output->bytes[output->size++] = value;
    return 1;
}

static int append_u32(kremniy_x86_64_code *output, uint32_t value) {
    return append_byte(output, (uint8_t)value) &&
           append_byte(output, (uint8_t)(value >> 8u)) &&
           append_byte(output, (uint8_t)(value >> 16u)) &&
           append_byte(output, (uint8_t)(value >> 24u));
}

static int append_u64(kremniy_x86_64_code *output, uint64_t value) {
    return append_u32(output, (uint32_t)value) &&
           append_u32(output, (uint32_t)(value >> 32u));
}

static int valid_register(uint8_t value) {
    return value <= 15u;
}

static int append_rex(kremniy_x86_64_code *output,
                      uint8_t reg, uint8_t rm) {
    uint8_t rex = UINT8_C(0x48);
    if (reg >= 8u) rex |= UINT8_C(0x04);
    if (rm >= 8u) rex |= UINT8_C(0x01);
    return append_byte(output, rex);
}

static int append_modrm_registers(kremniy_x86_64_code *output,
                                  uint8_t reg, uint8_t rm) {
    const uint8_t modrm = (uint8_t)(UINT8_C(0xC0) |
        ((uint8_t)(reg & 7u) << 3u) | (uint8_t)(rm & 7u));
    return append_byte(output, modrm);
}


/* Always use mod=10 and a four-byte displacement. This keeps RBP/R13 and
   RSP/R12 addressing unambiguous and avoids size-dependent relaxation. */
static int append_base_displacement(kremniy_x86_64_code *output,
                                    uint8_t reg_field, uint8_t base,
                                    int32_t displacement) {
    const uint8_t base_low = (uint8_t)(base & 7u);
    const uint8_t rm = base_low == 4u ? 4u : base_low;
    const uint8_t modrm = (uint8_t)(UINT8_C(0x80) |
        ((uint8_t)(reg_field & 7u) << 3u) | rm);

    if (!append_byte(output, modrm)) return 0;
    if (base_low == 4u) {
        /* SIB scale=1, no index, base=RSP/R12. */
        const uint8_t sib = (uint8_t)(UINT8_C(0x20) | base_low);
        if (!append_byte(output, sib)) return 0;
    }
    return append_u32(output, (uint32_t)displacement);
}

static int append_rip_displacement(kremniy_x86_64_code *output,
                                   uint8_t reg_field,
                                   int32_t displacement) {
    const uint8_t modrm = (uint8_t)(
        ((uint8_t)(reg_field & 7u) << 3u) | UINT8_C(0x05));
    return append_byte(output, modrm) &&
           append_u32(output, (uint32_t)displacement);
}

static int immediate_is_int32(int64_t immediate) {
    return immediate >= INT32_MIN && immediate <= INT32_MAX;
}

static kremniy_x86_64_status encode_memory_instruction(
    const kremniy_x86_64_instruction *instruction,
    kremniy_x86_64_code *output) {
    const uint8_t data_register = instruction->destination;
    const uint8_t base_register = instruction->source;
    int32_t displacement;
    uint8_t opcode;

    if (!valid_register(data_register) || !valid_register(base_register))
        return KREMNIY_X86_64_INVALID_REGISTER;
    if (!immediate_is_int32(instruction->immediate))
        return KREMNIY_X86_64_IMMEDIATE_RANGE;
    displacement = (int32_t)instruction->immediate;

    switch (instruction->opcode) {
    case KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32:
        opcode = UINT8_C(0x8B);
        break;
    case KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG:
        opcode = UINT8_C(0x89);
        break;
    case KREMNIY_X86_64_LEA_REG_BASE_DISP32:
        opcode = UINT8_C(0x8D);
        break;
    default:
        return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }

    if (!append_rex(output, data_register, base_register) ||
        !append_byte(output, opcode) ||
        !append_base_displacement(output, data_register, base_register,
                                  displacement))
        return KREMNIY_X86_64_LIMIT_EXCEEDED;
    return KREMNIY_X86_64_OK;
}

static kremniy_x86_64_status encode_rip_instruction(
    const kremniy_x86_64_instruction *instruction,
    kremniy_x86_64_code *output) {
    const uint8_t destination = instruction->destination;
    const uint8_t opcode = instruction->opcode ==
        KREMNIY_X86_64_MOV_REG_RIP_DISP32 ? UINT8_C(0x8B) : UINT8_C(0x8D);
    int32_t displacement;

    if (instruction->source != 0u)
        return KREMNIY_X86_64_INVALID_ARGUMENT;
    if (!valid_register(destination)) return KREMNIY_X86_64_INVALID_REGISTER;
    if (!immediate_is_int32(instruction->immediate))
        return KREMNIY_X86_64_IMMEDIATE_RANGE;
    displacement = (int32_t)instruction->immediate;

    if (!append_rex(output, destination, 0u) ||
        !append_byte(output, opcode) ||
        !append_rip_displacement(output, destination, displacement))
        return KREMNIY_X86_64_LIMIT_EXCEEDED;
    return KREMNIY_X86_64_OK;
}

static kremniy_x86_64_status encode_relative_branch(
    const kremniy_x86_64_instruction *instruction,
    kremniy_x86_64_code *output) {
    int32_t displacement;

    if (instruction->destination != 0u || instruction->source != 0u)
        return KREMNIY_X86_64_INVALID_ARGUMENT;
    if (!immediate_is_int32(instruction->immediate))
        return KREMNIY_X86_64_IMMEDIATE_RANGE;
    displacement = (int32_t)instruction->immediate;

    switch (instruction->opcode) {
    case KREMNIY_X86_64_JMP_REL32:
        if (!append_byte(output, UINT8_C(0xE9)))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        break;
    case KREMNIY_X86_64_CALL_REL32:
        if (!append_byte(output, UINT8_C(0xE8)))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        break;
    case KREMNIY_X86_64_JZ_REL32:
    case KREMNIY_X86_64_JNZ_REL32:
        if (!append_byte(output, UINT8_C(0x0F)) ||
            !append_byte(output, instruction->opcode ==
                KREMNIY_X86_64_JZ_REL32 ? UINT8_C(0x84) : UINT8_C(0x85)))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        break;
    default:
        return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }

    return append_u32(output, (uint32_t)displacement)
        ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
}

static kremniy_x86_64_status encode_one(
    const kremniy_x86_64_instruction *instruction,
    kremniy_x86_64_code *output) {
    const uint8_t destination = instruction->destination;
    const uint8_t source = instruction->source;

    switch (instruction->opcode) {
    case KREMNIY_X86_64_NOP:
        if (destination != 0u || source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(output, UINT8_C(0x90))
            ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_RET:
        if (destination != 0u || source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(output, UINT8_C(0xC3))
            ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_SYSCALL:
        if (destination != 0u || source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!append_byte(output, UINT8_C(0x0F)) ||
            !append_byte(output, UINT8_C(0x05)))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_INT3:
        if (destination != 0u || source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(output, UINT8_C(0xCC))
            ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_LEAVE:
        if (destination != 0u || source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        return append_byte(output, UINT8_C(0xC9))
            ? KREMNIY_X86_64_OK : KREMNIY_X86_64_LIMIT_EXCEEDED;
    case KREMNIY_X86_64_PUSH_REG:
    case KREMNIY_X86_64_POP_REG:
        if (source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!valid_register(destination)) return KREMNIY_X86_64_INVALID_REGISTER;
        if (destination >= 8u && !append_byte(output, UINT8_C(0x41)))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        if (!append_byte(output, (uint8_t)(
            (instruction->opcode == KREMNIY_X86_64_PUSH_REG
                ? UINT8_C(0x50) : UINT8_C(0x58)) + (destination & 7u))))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_IMM64:
        if (source != 0u) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!valid_register(destination)) return KREMNIY_X86_64_INVALID_REGISTER;
        if (!append_byte(output, (uint8_t)(UINT8_C(0x48) |
                (destination >= 8u ? UINT8_C(0x01) : UINT8_C(0x00))) ) ||
            !append_byte(output, (uint8_t)(UINT8_C(0xB8) + (destination & 7u))) ||
            !append_u64(output, (uint64_t)instruction->immediate))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_REG:
    case KREMNIY_X86_64_XOR_REG_REG:
    case KREMNIY_X86_64_ADD_REG_REG:
    case KREMNIY_X86_64_SUB_REG_REG:
    case KREMNIY_X86_64_CMP_REG_REG:
    case KREMNIY_X86_64_TEST_REG_REG:
        if (instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!valid_register(destination) || !valid_register(source))
            return KREMNIY_X86_64_INVALID_REGISTER;
        if (!append_rex(output, source, destination))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        if (!append_byte(output,
            instruction->opcode == KREMNIY_X86_64_MOV_REG_REG ? UINT8_C(0x89) :
            instruction->opcode == KREMNIY_X86_64_XOR_REG_REG ? UINT8_C(0x31) :
            instruction->opcode == KREMNIY_X86_64_ADD_REG_REG ? UINT8_C(0x01) :
            instruction->opcode == KREMNIY_X86_64_SUB_REG_REG ? UINT8_C(0x29) :
            instruction->opcode == KREMNIY_X86_64_CMP_REG_REG ? UINT8_C(0x39) :
                                                                  UINT8_C(0x85)) ||
            !append_modrm_registers(output, source, destination))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_ADD_REG_IMM32:
    case KREMNIY_X86_64_SUB_REG_IMM32:
        if (source != 0u) return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!valid_register(destination)) return KREMNIY_X86_64_INVALID_REGISTER;
        if (instruction->immediate < INT32_MIN || instruction->immediate > INT32_MAX)
            return KREMNIY_X86_64_IMMEDIATE_RANGE;
        if (!append_byte(output, (uint8_t)(UINT8_C(0x48) |
                (destination >= 8u ? UINT8_C(0x01) : UINT8_C(0x00)))) ||
            !append_byte(output, UINT8_C(0x81)) ||
            !append_byte(output, (uint8_t)(
                (instruction->opcode == KREMNIY_X86_64_ADD_REG_IMM32
                    ? UINT8_C(0xC0) : UINT8_C(0xE8)) + (destination & 7u))) ||
            !append_u32(output, (uint32_t)(int32_t)instruction->immediate))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_JMP_REG:
    case KREMNIY_X86_64_CALL_REG:
        if (source != 0u || instruction->immediate != 0)
            return KREMNIY_X86_64_INVALID_ARGUMENT;
        if (!valid_register(destination)) return KREMNIY_X86_64_INVALID_REGISTER;
        if ((destination >= 8u && !append_byte(output, UINT8_C(0x41))) ||
            !append_byte(output, UINT8_C(0xFF)) ||
            !append_byte(output, (uint8_t)(
                (instruction->opcode == KREMNIY_X86_64_CALL_REG
                    ? UINT8_C(0xD0) : UINT8_C(0xE0)) + (destination & 7u))))
            return KREMNIY_X86_64_LIMIT_EXCEEDED;
        return KREMNIY_X86_64_OK;
    case KREMNIY_X86_64_MOV_REG_MEM_BASE_DISP32:
    case KREMNIY_X86_64_MOV_MEM_BASE_DISP32_REG:
    case KREMNIY_X86_64_LEA_REG_BASE_DISP32:
        return encode_memory_instruction(instruction, output);
    case KREMNIY_X86_64_MOV_REG_RIP_DISP32:
    case KREMNIY_X86_64_LEA_REG_RIP_DISP32:
        return encode_rip_instruction(instruction, output);
    case KREMNIY_X86_64_JMP_REL32:
    case KREMNIY_X86_64_CALL_REL32:
    case KREMNIY_X86_64_JZ_REL32:
    case KREMNIY_X86_64_JNZ_REL32:
        return encode_relative_branch(instruction, output);
    default:
        return KREMNIY_X86_64_UNSUPPORTED_INSTRUCTION;
    }
}

kremniy_x86_64_status kremniy_x86_64_encode(
    const kremniy_x86_64_instruction *instructions,
    size_t instruction_count,
    kremniy_x86_64_code *output) {
    kremniy_x86_64_code result;
    size_t index;
    if (output == NULL || (instruction_count != 0u && instructions == NULL))
        return KREMNIY_X86_64_INVALID_ARGUMENT;
    if (instruction_count == 0u ||
        instruction_count > KREMNIY_X86_64_MAX_INSTRUCTIONS)
        return KREMNIY_X86_64_LIMIT_EXCEEDED;

    memset(&result, 0, sizeof(result));
    for (index = 0u; index < instruction_count; ++index) {
        const kremniy_x86_64_status status = encode_one(&instructions[index], &result);
        if (status != KREMNIY_X86_64_OK) return status;
    }
    *output = result;
    return KREMNIY_X86_64_OK;
}

const char *kremniy_x86_64_status_code(kremniy_x86_64_status status) {
    static const char *const codes[] = {
        "KREMNIY-X86-64-0000",
        "KREMNIY-X86-64-0001",
        "KREMNIY-X86-64-0002",
        "KREMNIY-X86-64-0003",
        "KREMNIY-X86-64-0004",
        "KREMNIY-X86-64-0005"
    };
    return (unsigned)status < (sizeof(codes) / sizeof(codes[0]))
        ? codes[(unsigned)status] : "KREMNIY-X86-64-UNKNOWN";
}
