#include "pytyliki_dabi64_codegen.h"

#include "pytyliki_source.h"
#include "kremniy_elf64.h"

#include <stdio.h>
#include <string.h>

#define SOURCE_CAPACITY ((size_t)PYTYLIKI_SOURCE_MAX_BYTES + 1u)
#define OBJECT_CAPACITY KREMNIY_ELF64_MAX_OBJECT_SIZE

static char source_buffer[SOURCE_CAPACITY];
static uint8_t object_buffer[OBJECT_CAPACITY];
static pytyliki_source_module_v1 parsed_module;

static int read_source_file(const char *path, size_t *length_out) {
    FILE *file;
    size_t length;
    int extra;

    if (path == NULL || length_out == NULL) return 0;
    file = fopen(path, "rb");
    if (file == NULL) return 0;
    length = fread(source_buffer, 1u, sizeof(source_buffer), file);
    if (ferror(file)) {
        (void)fclose(file);
        return 0;
    }
    extra = fgetc(file);
    if (fclose(file) != 0) return 0;
    if (extra != EOF || length > PYTYLIKI_SOURCE_MAX_BYTES) return -1;
    *length_out = length;
    return 1;
}

int main(int argc, char **argv) {
    pytyliki_source_report_v1 source_report;
    pytyliki_dabi64_codegen_report_v1 codegen_report;
    pytyliki_source_status_v1 source_status;
    pytyliki_dabi64_codegen_status_v1 codegen_status;
    FILE *output_file;
    size_t source_length = 0u;
    size_t object_length = 0u;
    int read_status;

    if (argc != 4) {
        (void)fprintf(stderr,
            "usage: pytyliki-dabi64-compile <source.ptl> <function> <output.o>\n");
        return 2;
    }

    read_status = read_source_file(argv[1], &source_length);
    if (read_status == 0) {
        (void)fprintf(stderr, "cannot read source file: %s\n", argv[1]);
        return 2;
    }
    if (read_status < 0) {
        (void)fprintf(stderr, "source file exceeds the 64 KiB limit\n");
        return 2;
    }

    source_status = pytyliki_source_parse_v1(
        source_buffer, source_length, &parsed_module, &source_report);
    if (source_status != PYTYLIKI_SOURCE_OK) {
        (void)fprintf(stderr, "%s:%u:%u: %s: %s\n",
            argv[1], source_report.line, source_report.column,
            pytyliki_source_status_code_v1(source_status),
            source_report.message);
        return 1;
    }

    codegen_status = pytyliki_dabi64_codegen_object_v1(
        &parsed_module, argv[2], object_buffer, sizeof(object_buffer),
        &object_length, &codegen_report);
    if (codegen_status != PYTYLIKI_DABI64_CODEGEN_OK) {
        (void)fprintf(stderr, "%s: %s: %s\n",
            pytyliki_dabi64_codegen_status_code_v1(codegen_status),
            argv[2], codegen_report.message);
        return 1;
    }

    output_file = fopen(argv[3], "wb");
    if (output_file == NULL) {
        (void)fprintf(stderr, "cannot create object file: %s\n", argv[3]);
        return 2;
    }
    {
        const size_t bytes_written =
            fwrite(object_buffer, 1u, object_length, output_file);
        const int close_status = fclose(output_file);
        if (bytes_written != object_length || close_status != 0) {
            (void)remove(argv[3]);
            (void)fprintf(stderr,
                "failed to write complete object file: %s\\n", argv[3]);
            return 2;
        }
    }

    (void)printf("DABI64 ELF64 object emitted: %s (%zu bytes, symbol=%s)\n",
                 argv[3], object_length, argv[2]);
    (void)puts("note: object generation only; no linking, loading or execution occurred");
    return 0;
}
