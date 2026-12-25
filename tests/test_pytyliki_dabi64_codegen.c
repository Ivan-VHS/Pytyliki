#include "pytyliki_dabi64_codegen.h"

#include "kremniy_elf64.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static pytyliki_source_module_v1 module;
static pytyliki_source_report_v1 parse_report;
static pytyliki_dabi64_codegen_report_v1 codegen_report;

static const char source[] =
    "module duck.dabi64.identity;\n"
    "target x86_64;\n"
    "fn return_first(left: i64) -> i64 effects(pure) {\n"
    "    return left;\n"
    "}\n"
    "fn return_second(left: i64, right: i64) -> i64 effects(pure) {\n"
    "    return right;\n"
    "}\n";

static uint16_t read_u16(const uint8_t *data, size_t offset) {
    return (uint16_t)((uint16_t)data[offset] |
        ((uint16_t)data[offset + 1u] << 8u));
}

static uint32_t read_u32(const uint8_t *data, size_t offset) {
    return (uint32_t)data[offset] |
        ((uint32_t)data[offset + 1u] << 8u) |
        ((uint32_t)data[offset + 2u] << 16u) |
        ((uint32_t)data[offset + 3u] << 24u);
}

static uint64_t read_u64(const uint8_t *data, size_t offset) {
    return (uint64_t)read_u32(data, offset) |
        ((uint64_t)read_u32(data, offset + 4u) << 32u);
}

static size_t find_section(
    const uint8_t *object,
    size_t section_table,
    uint16_t section_count,
    uint16_t string_table_index,
    const char *wanted) {
    const size_t string_header = section_table +
        ((size_t)string_table_index * 64u);
    const size_t string_offset = (size_t)read_u64(object, string_header + 24u);
    const size_t string_size = (size_t)read_u64(object, string_header + 32u);
    const char *strings = (const char *)(object + string_offset);
    uint16_t index;

    for (index = 1u; index < section_count; ++index) {
        const size_t header = section_table + ((size_t)index * 64u);
        const uint32_t name_offset = read_u32(object, header);
        if ((size_t)name_offset >= string_size) continue;
        if (strcmp(strings + name_offset, wanted) == 0) return header;
    }
    return 0u;
}

int main(void) {
    uint8_t object[KREMNIY_ELF64_MAX_OBJECT_SIZE];
    size_t object_size = 0u;
    size_t section_table;
    size_t text_header;
    size_t note_header;
    size_t text_offset;
    size_t text_size;
    size_t note_offset;
    size_t note_size;
    const uint8_t *code;

    assert(pytyliki_source_parse_v1(
        source, sizeof(source) - 1u, &module, &parse_report) ==
        PYTYLIKI_SOURCE_OK);
    assert(module.function_count == 2u);

    assert(pytyliki_dabi64_codegen_object_v1(
        &module, "return_second", object, sizeof(object),
        &object_size, &codegen_report) == PYTYLIKI_DABI64_CODEGEN_OK);
    assert(object_size > 0u && object_size <= sizeof(object));
    assert(codegen_report.status == PYTYLIKI_DABI64_CODEGEN_OK);
    assert(codegen_report.function_index == 1u);

    assert(object[0] == 0x7fu && object[1] == (uint8_t)'E' &&
           object[2] == (uint8_t)'L' && object[3] == (uint8_t)'F');
    assert(object[4] == 2u);
    assert(object[5] == 1u);
    assert(object[7] == KREMNIY_ELF64_DABI64_OSABI);
    assert(read_u16(object, 16u) == 1u);
    assert(read_u16(object, 18u) == 62u);
    section_table = (size_t)read_u64(object, 40u);
    assert(read_u16(object, 60u) == 6u);
    assert(read_u16(object, 62u) == 5u);

    text_header = find_section(object, section_table, 6u, 5u, ".text");
    note_header = find_section(object, section_table, 6u, 5u,
                               ".note.duckos.abi");
    assert(text_header != 0u && note_header != 0u);
    assert(read_u32(object, note_header + 4u) == 7u);
    assert(read_u32(object, note_header + 8u) == 0u);
    note_offset = (size_t)read_u64(object, note_header + 24u);
    note_size = (size_t)read_u64(object, note_header + 32u);
    assert(read_u32(object, note_offset) == 7u);
    assert(read_u32(object, note_offset + 4u) == 16u);
    assert(read_u32(object, note_offset + 8u) ==
           KREMNIY_ELF64_DABI64_NOTE_TYPE);
    assert(memcmp(object + note_offset + 12u, "DUCKOS", 6u) == 0);
    assert(object[note_offset + 18u] == 0u);
    assert(read_u32(object, note_offset + 20u) == 1u);
    assert(read_u32(object, note_offset + 24u) == 0u);
    assert(read_u32(object, note_offset + 28u) == 1u);
    assert(read_u32(object, note_offset + 32u) == 0u);
    assert(note_size == 36u);

    text_offset = (size_t)read_u64(object, text_header + 24u);
    text_size = (size_t)read_u64(object, text_header + 32u);
    assert(read_u32(object, text_header + 4u) == 1u);
    assert(text_size > 0u && text_size < 128u);
    code = object + text_offset;

    /* DABI64 return_second: frame[R10] -> arguments[1].payload -> result[R11]. */
    {
        static const uint8_t load_frame_argument[] = {
            0x49u, 0x8Bu, 0x82u, 0x20u, 0x00u, 0x00u, 0x00u
        };
        static const uint8_t load_second_payload[] = {
            0x48u, 0x8Bu, 0x80u, 0x10u, 0x00u, 0x00u, 0x00u
        };
        static const uint8_t store_payload[] = {
            0x49u, 0x89u, 0x83u, 0x00u, 0x00u, 0x00u, 0x00u
        };
        static const uint8_t set_i64_tag[] = {
            0x48u, 0xB8u, 0x01u, 0x00u, 0x00u, 0x00u,
            0x00u, 0x00u, 0x00u, 0x00u
        };
        static const uint8_t store_kind_flags[] = {
            0x49u, 0x89u, 0x83u, 0x08u, 0x00u, 0x00u, 0x00u
        };
        static const uint8_t success_status[] = {0x48u, 0x31u, 0xC0u, 0xC3u};
        size_t cursor = 0u;
        assert(text_size == sizeof(load_frame_argument) +
                            sizeof(load_second_payload) +
                            sizeof(store_payload) + sizeof(set_i64_tag) +
                            sizeof(store_kind_flags) + sizeof(success_status));
        assert(memcmp(code + cursor, load_frame_argument,
                      sizeof(load_frame_argument)) == 0);
        cursor += sizeof(load_frame_argument);
        assert(memcmp(code + cursor, load_second_payload,
                      sizeof(load_second_payload)) == 0);
        cursor += sizeof(load_second_payload);
        assert(memcmp(code + cursor, store_payload,
                      sizeof(store_payload)) == 0);
        cursor += sizeof(store_payload);
        assert(memcmp(code + cursor, set_i64_tag, sizeof(set_i64_tag)) == 0);
        cursor += sizeof(set_i64_tag);
        assert(memcmp(code + cursor, store_kind_flags,
                      sizeof(store_kind_flags)) == 0);
        cursor += sizeof(store_kind_flags);
        assert(memcmp(code + cursor, success_status,
                      sizeof(success_status)) == 0);
    }

    {
        uint8_t untouched[8];
        size_t written = 99u;
        memset(untouched, 0xA5, sizeof(untouched));
        assert(pytyliki_dabi64_codegen_object_v1(
            &module, "return_second", untouched, sizeof(untouched),
            &written, &codegen_report) ==
            PYTYLIKI_DABI64_CODEGEN_OBJECT_FAILED);
        assert(written == 0u);
        assert(untouched[0] == 0xA5u);
    }

    assert(pytyliki_dabi64_codegen_object_v1(
        &module, "missing", object, sizeof(object),
        &object_size, &codegen_report) ==
        PYTYLIKI_DABI64_CODEGEN_FUNCTION_NOT_FOUND);

    puts("Pytyliki DABI64 x86-64 codegen and ELF note tests passed");
    return 0;
}
