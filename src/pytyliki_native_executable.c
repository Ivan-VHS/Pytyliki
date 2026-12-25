#include "pytyliki_native_compiler.h"

#include <stdio.h>
#include <string.h>

#define PYTYLIKI_ELF64_HEADER_BYTES UINT32_C(64)
#define PYTYLIKI_ELF64_PROGRAM_HEADER_BYTES UINT32_C(56)
#define PYTYLIKI_ELF64_PROGRAM_HEADER_COUNT UINT32_C(2)
#define PYTYLIKI_ELF64_STUB_BYTES UINT32_C(14)
#define PYTYLIKI_ELF64_CODE_OFFSET \
    (PYTYLIKI_ELF64_HEADER_BYTES + \
     PYTYLIKI_ELF64_PROGRAM_HEADER_BYTES * \
     PYTYLIKI_ELF64_PROGRAM_HEADER_COUNT)
#define PYTYLIKI_ELF64_BASE_ADDRESS UINT64_C(0x400000)

static void write_le16(uint8_t *destination, uint16_t value) {
    destination[0] = (uint8_t)value;
    destination[1] = (uint8_t)(value >> 8);
}

static void write_le32(uint8_t *destination, uint32_t value) {
    destination[0] = (uint8_t)value;
    destination[1] = (uint8_t)(value >> 8);
    destination[2] = (uint8_t)(value >> 16);
    destination[3] = (uint8_t)(value >> 24);
}

static void write_le64(uint8_t *destination, uint64_t value) {
    write_le32(destination, (uint32_t)value);
    write_le32(destination + 4u, (uint32_t)(value >> 32));
}

static pytyliki_native_status_v1 fail_executable(
    pytyliki_native_report_v1 *report,
    pytyliki_native_status_v1 status,
    const char *message) {
    if (report != NULL) {
        memset(report, 0, sizeof(*report));
        report->struct_size = (uint32_t)sizeof(*report);
        report->status = (uint32_t)status;
        (void)snprintf(report->message, sizeof(report->message), "%s", message);
    }
    return status;
}

static pytyliki_native_status_v1 write_static_elf64(
    const uint8_t *code, uint32_t code_size,
    pytyliki_native_buffer_v1 *output) {
    static const uint8_t entry_stub[PYTYLIKI_ELF64_STUB_BYTES] = {
        0xE8u, 0x09u, 0x00u, 0x00u, 0x00u, /* call main body */
        0x89u, 0xC7u,                     /* mov edi, eax */
        0xB8u, 0x3Cu, 0x00u, 0x00u, 0x00u, /* Linux SYS_exit */
        0x0Fu, 0x05u                      /* syscall */
    };
    uint8_t *image;
    uint32_t total_size;
    const uint32_t code_offset = PYTYLIKI_ELF64_CODE_OFFSET;

    if (code == NULL || output == NULL || output->data == NULL)
        return PYTYLIKI_NATIVE_INVALID_ARGUMENT;
    if (code_size > UINT32_MAX - code_offset - PYTYLIKI_ELF64_STUB_BYTES)
        return PYTYLIKI_NATIVE_LIMIT_EXCEEDED;
    total_size = code_offset + PYTYLIKI_ELF64_STUB_BYTES + code_size;
    if (output->capacity < total_size)
        return PYTYLIKI_NATIVE_OUTPUT_TOO_SMALL;

    image = output->data;
    memset(image, 0, total_size);
    image[0] = 0x7Fu;
    image[1] = 'E';
    image[2] = 'L';
    image[3] = 'F';
    image[4] = 2u; /* ELFCLASS64 */
    image[5] = 1u; /* ELFDATA2LSB */
    image[6] = 1u; /* EV_CURRENT */
    write_le16(image + 16u, 2u); /* ET_EXEC */
    write_le16(image + 18u, 62u); /* EM_X86_64 */
    write_le32(image + 20u, 1u);
    write_le64(image + 24u,
               PYTYLIKI_ELF64_BASE_ADDRESS + code_offset);
    write_le64(image + 32u, PYTYLIKI_ELF64_HEADER_BYTES);
    write_le16(image + 52u, PYTYLIKI_ELF64_HEADER_BYTES);
    write_le16(image + 54u, PYTYLIKI_ELF64_PROGRAM_HEADER_BYTES);
    write_le16(image + 56u, PYTYLIKI_ELF64_PROGRAM_HEADER_COUNT);

    /* One read/execute load segment contains the headers and code. */
    write_le32(image + 64u, 1u); /* PT_LOAD */
    write_le32(image + 68u, 5u); /* PF_R | PF_X; never writable */
    write_le64(image + 72u, 0u);
    write_le64(image + 80u, PYTYLIKI_ELF64_BASE_ADDRESS);
    write_le64(image + 88u, PYTYLIKI_ELF64_BASE_ADDRESS);
    write_le64(image + 96u, total_size);
    write_le64(image + 104u, total_size);
    write_le64(image + 112u, UINT64_C(0x1000));

    /* Explicitly request a non-executable read/write process stack. */
    write_le32(image + 120u, UINT32_C(0x6474E551)); /* PT_GNU_STACK */
    write_le32(image + 124u, 6u); /* PF_R | PF_W, without PF_X */
    write_le64(image + 168u, 16u);

    memcpy(image + PYTYLIKI_ELF64_HEADER_BYTES +
           PYTYLIKI_ELF64_PROGRAM_HEADER_BYTES,
           entry_stub, sizeof(entry_stub));
    memcpy(image + code_offset + PYTYLIKI_ELF64_STUB_BYTES,
           code, code_size);
    output->size = total_size;
    return PYTYLIKI_NATIVE_OK;
}

pytyliki_native_status_v1 pytyliki_native_compile_executable_v1(
    const char *source, size_t source_length,
    pytyliki_native_arena_v1 *arena,
    pytyliki_native_buffer_v1 *output,
    pytyliki_native_report_v1 *report) {
    pytyliki_source_module_v1 *module;
    pytyliki_source_report_v1 source_report;
    pytyliki_native_ref_v1 module_ref;
    pytyliki_native_options_v1 options = {
        PYTYLIKI_NATIVE_ABI_SYSV_AMD64,
        PYTYLIKI_NATIVE_OBJECT_RAW,
        0u
    };
    uint8_t raw_code[PYTYLIKI_NATIVE_MAX_CODE];
    pytyliki_native_buffer_v1 raw_output = {
        raw_code, (uint32_t)sizeof(raw_code), 0u
    };
    pytyliki_native_status_v1 status;

    if (output != NULL) output->size = 0u;
    if (report != NULL) memset(report, 0, sizeof(*report));
    if (source == NULL || source_length == 0u || arena == NULL ||
        arena->memory == NULL || output == NULL || output->data == NULL) {
        return fail_executable(report, PYTYLIKI_NATIVE_INVALID_ARGUMENT,
                               "executable compiler requires source, arena and output");
    }
    if (source_length > PYTYLIKI_SOURCE_MAX_BYTES) {
        return fail_executable(report, PYTYLIKI_NATIVE_LIMIT_EXCEEDED,
                               "source exceeds the Pytyliki Core v1 byte limit");
    }

    pytyliki_native_arena_reset_v1(arena);
    module_ref = pytyliki_native_arena_alloc_v1(
        arena, (uint32_t)sizeof(*module),
        (uint32_t)_Alignof(pytyliki_source_module_v1));
    if (module_ref == PYTYLIKI_NATIVE_REF_NONE) {
        return fail_executable(report, PYTYLIKI_NATIVE_ARENA_EXHAUSTED,
                               "arena cannot hold the bounded source module");
    }
    module = (pytyliki_source_module_v1 *)pytyliki_native_arena_resolve_v1(
        arena, module_ref, (uint32_t)sizeof(*module));
    if (module == NULL) {
        return fail_executable(report, PYTYLIKI_NATIVE_ARENA_EXHAUSTED,
                               "source module allocation is outside the arena");
    }

    memset(&source_report, 0, sizeof(source_report));
    status = (pytyliki_native_status_v1)pytyliki_source_parse_v1(
        source, source_length, module, &source_report);
    if (status != PYTYLIKI_NATIVE_OK) {
        return fail_executable(
            report, PYTYLIKI_NATIVE_SOURCE_INVALID,
            source_report.message[0] == '\0'
                ? "Pytyliki source frontend rejected the executable"
                : source_report.message);
    }

    if (strcmp(module->target, "x86_64") != 0 ||
        module->function_count != 1u ||
        strcmp(module->functions[0].name, "main") != 0 ||
        module->functions[0].parameter_count != 0u ||
        module->functions[0].effects != 0u ||
        module->functions[0].is_comptime != 0u ||
        (module->functions[0].return_type != PYTYLIKI_TYPE_U64 &&
         module->functions[0].return_type != PYTYLIKI_TYPE_U32 &&
         module->functions[0].return_type != PYTYLIKI_TYPE_BOOL)) {
        return fail_executable(
            report, PYTYLIKI_NATIVE_UNSUPPORTED,
            "ELF64 executable v1 requires one pure main() -> u64|u32|bool on x86_64");
    }

    status = pytyliki_native_compile_module_v1(
        module, &options, arena, &raw_output, report);
    if (status != PYTYLIKI_NATIVE_OK) return status;

    status = write_static_elf64(raw_output.data, raw_output.size, output);
    if (status != PYTYLIKI_NATIVE_OK) {
        return fail_executable(report, status,
                               "static ELF64 executable output buffer is too small or invalid");
    }
    return fail_executable(
        report, PYTYLIKI_NATIVE_OK,
        "emitted static Linux x86_64 ET_EXEC; main() result becomes the exit status");
}
