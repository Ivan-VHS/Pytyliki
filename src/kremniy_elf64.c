#include "kremniy_elf64.h"

#include <string.h>

#define ELF_HEADER_SIZE 64u
#define ELF_SECTION_HEADER_SIZE 64u
#define ELF_SYMBOL_SIZE 24u
#define ELF_SECTION_COUNT 5u

#define ELF_ET_REL 1u
#define ELF_EM_X86_64 62u
#define ELF_EV_CURRENT 1u
#define ELF_SHT_PROGBITS 1u
#define ELF_SHT_SYMTAB 2u
#define ELF_SHT_STRTAB 3u
#define ELF_SHF_ALLOC UINT64_C(0x2)
#define ELF_SHF_EXECINSTR UINT64_C(0x4)
#define ELF_STT_SECTION 3u
#define ELF_STT_FUNC 2u
#define ELF_STB_GLOBAL 1u

#define TEXT_OFFSET 64u
#define TEXT_SIZE 6u
#define SYMTAB_OFFSET 72u
#define SYMTAB_SIZE 72u
#define STRTAB_OFFSET 144u
#define STRTAB_SIZE 24u
#define SHSTRTAB_OFFSET 168u
#define SHSTRTAB_SIZE 33u
#define SECTION_TABLE_OFFSET 208u

static const uint8_t probe_code[TEXT_SIZE] = {
    UINT8_C(0xb8), UINT8_C(0x2a), UINT8_C(0x00),
    UINT8_C(0x00), UINT8_C(0x00), UINT8_C(0xc3)
};

static const char symbol_strings[] = "\0kremniy_contract_probe";
static const char section_strings[] =
    "\0.text\0.symtab\0.strtab\0.shstrtab";

static void put_u16(uint8_t *output, size_t offset, uint16_t value) {
    output[offset] = (uint8_t)(value & UINT16_C(0xff));
    output[offset + 1u] = (uint8_t)(value >> 8);
}

static void put_u32(uint8_t *output, size_t offset, uint32_t value) {
    output[offset] = (uint8_t)(value & UINT32_C(0xff));
    output[offset + 1u] = (uint8_t)((value >> 8) & UINT32_C(0xff));
    output[offset + 2u] = (uint8_t)((value >> 16) & UINT32_C(0xff));
    output[offset + 3u] = (uint8_t)(value >> 24);
}

static void put_u64(uint8_t *output, size_t offset, uint64_t value) {
    put_u32(output, offset, (uint32_t)(value & UINT64_C(0xffffffff)));
    put_u32(output, offset + 4u, (uint32_t)(value >> 32));
}

static void put_section(uint8_t *output, size_t base,
                        uint32_t name, uint32_t type, uint64_t flags,
                        uint64_t offset, uint64_t size,
                        uint32_t link, uint32_t info,
                        uint64_t alignment, uint64_t entry_size) {
    put_u32(output, base, name);
    put_u32(output, base + 4u, type);
    put_u64(output, base + 8u, flags);
    put_u64(output, base + 16u, 0u);
    put_u64(output, base + 24u, offset);
    put_u64(output, base + 32u, size);
    put_u32(output, base + 40u, link);
    put_u32(output, base + 44u, info);
    put_u64(output, base + 48u, alignment);
    put_u64(output, base + 56u, entry_size);
}

static void put_symbol(uint8_t *output, size_t base,
                       uint32_t name, uint8_t info,
                       uint16_t section_index, uint64_t value,
                       uint64_t size) {
    put_u32(output, base, name);
    output[base + 4u] = info;
    output[base + 5u] = 0u;
    put_u16(output, base + 6u, section_index);
    put_u64(output, base + 8u, value);
    put_u64(output, base + 16u, size);
}

kremniy_elf64_status kremniy_emit_probe_elf64(uint8_t *output,
                                              size_t capacity,
                                              size_t *written) {
    size_t section_base;
    if (output == NULL || written == NULL)
        return KREMNIY_ELF64_INVALID_ARGUMENT;
    *written = 0u;
    if (capacity < KREMNIY_ELF64_PROBE_SIZE)
        return KREMNIY_ELF64_BUFFER_TOO_SMALL;

    memset(output, 0, KREMNIY_ELF64_PROBE_SIZE);

    /* ELF64 little-endian System V relocatable object header. */
    output[0] = UINT8_C(0x7f);
    output[1] = (uint8_t)'E';
    output[2] = (uint8_t)'L';
    output[3] = (uint8_t)'F';
    output[4] = 2u; /* ELFCLASS64 */
    output[5] = 1u; /* ELFDATA2LSB */
    output[6] = (uint8_t)ELF_EV_CURRENT;
    put_u16(output, 16u, (uint16_t)ELF_ET_REL);
    put_u16(output, 18u, (uint16_t)ELF_EM_X86_64);
    put_u32(output, 20u, ELF_EV_CURRENT);
    put_u64(output, 24u, 0u);
    put_u64(output, 32u, 0u);
    put_u64(output, 40u, SECTION_TABLE_OFFSET);
    put_u32(output, 48u, 0u);
    put_u16(output, 52u, ELF_HEADER_SIZE);
    put_u16(output, 54u, 0u);
    put_u16(output, 56u, 0u);
    put_u16(output, 58u, ELF_SECTION_HEADER_SIZE);
    put_u16(output, 60u, ELF_SECTION_COUNT);
    put_u16(output, 62u, 4u); /* .shstrtab */

    memcpy(output + TEXT_OFFSET, probe_code, sizeof(probe_code));

    /* Null symbol, local .text section symbol, global function symbol. */
    put_symbol(output, SYMTAB_OFFSET, 0u, 0u, 0u, 0u, 0u);
    put_symbol(output, SYMTAB_OFFSET + ELF_SYMBOL_SIZE, 0u,
               (uint8_t)ELF_STT_SECTION, 1u, 0u, 0u);
    put_symbol(output, SYMTAB_OFFSET + (2u * ELF_SYMBOL_SIZE), 1u,
               (uint8_t)((ELF_STB_GLOBAL << 4) | ELF_STT_FUNC),
               1u, 0u, TEXT_SIZE);

    memcpy(output + STRTAB_OFFSET, symbol_strings, sizeof(symbol_strings));
    memcpy(output + SHSTRTAB_OFFSET, section_strings, sizeof(section_strings));

    section_base = SECTION_TABLE_OFFSET;
    put_section(output, section_base, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    put_section(output, section_base + ELF_SECTION_HEADER_SIZE,
                1u, ELF_SHT_PROGBITS,
                ELF_SHF_ALLOC | ELF_SHF_EXECINSTR,
                TEXT_OFFSET, TEXT_SIZE, 0u, 0u, 16u, 0u);
    put_section(output, section_base + (2u * ELF_SECTION_HEADER_SIZE),
                7u, ELF_SHT_SYMTAB, 0u,
                SYMTAB_OFFSET, SYMTAB_SIZE, 3u, 2u, 8u, ELF_SYMBOL_SIZE);
    put_section(output, section_base + (3u * ELF_SECTION_HEADER_SIZE),
                15u, ELF_SHT_STRTAB, 0u,
                STRTAB_OFFSET, STRTAB_SIZE, 0u, 0u, 1u, 0u);
    put_section(output, section_base + (4u * ELF_SECTION_HEADER_SIZE),
                23u, ELF_SHT_STRTAB, 0u,
                SHSTRTAB_OFFSET, SHSTRTAB_SIZE, 0u, 0u, 1u, 0u);

    *written = KREMNIY_ELF64_PROBE_SIZE;
    return KREMNIY_ELF64_OK;
}

const char *kremniy_elf64_status_code(kremniy_elf64_status status) {
    static const char *const codes[] = {
        "KREMNIY-ELF64-0000",
        "KREMNIY-ELF64-0001",
        "KREMNIY-ELF64-0002"
    };
    return (unsigned)status < (sizeof(codes) / sizeof(codes[0]))
        ? codes[(unsigned)status] : "KREMNIY-ELF64-UNKNOWN";
}
