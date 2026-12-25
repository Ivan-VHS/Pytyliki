#include "pytyliki_dabi64.h"
#include "pytyliki_source.h"
#include "pytyliki_tir.h"

#include <stdio.h>
#include <string.h>

#define SOURCE_CAPACITY ((size_t)PYTYLIKI_SOURCE_MAX_BYTES + 1u)

static char source_text[SOURCE_CAPACITY];
static pytyliki_source_module_v1 source_module;
static pytyliki_tir_module_v1 typed_module;

static int read_source_file(const char *path, size_t *length_out) {
    FILE *input;
    size_t length;
    int extra;
    if (path == NULL || length_out == NULL) return 0;
    input = fopen(path, "rb");
    if (input == NULL) return 0;
    length = fread(source_text, 1u, sizeof(source_text), input);
    if (ferror(input)) {
        (void)fclose(input);
        return 0;
    }
    extra = fgetc(input);
    if (fclose(input) != 0) return 0;
    if (extra != EOF || length > PYTYLIKI_SOURCE_MAX_BYTES) return -1;
    *length_out = length;
    return 1;
}

static int compile_source(const char *source_path, const char *output_path) {
    pytyliki_source_report_v1 source_report;
    pytyliki_tir_report_v1 tir_report;
    pytyliki_dabi64_report_v1 backend_report;
    pytyliki_source_status_v1 source_status;
    pytyliki_tir_status_v1 tir_status;
    pytyliki_dabi64_status_v1 backend_status;
    size_t source_length = 0u;
    int read_status;
    FILE *output;

    read_status = read_source_file(source_path, &source_length);
    if (read_status == 0) {
        (void)fprintf(stderr, "pytyliki-compile: cannot read '%s'\n", source_path);
        return 2;
    }
    if (read_status < 0) {
        (void)fprintf(stderr, "pytyliki-compile: source exceeds 64 KiB\n");
        return 2;
    }

    source_status = pytyliki_source_parse_v1(
        source_text, source_length, &source_module, &source_report);
    if (source_status != PYTYLIKI_SOURCE_OK) {
        (void)fprintf(stderr, "%s:%u:%u: %s: %s\n",
                      source_path, source_report.line, source_report.column,
                      pytyliki_source_status_code_v1(source_status),
                      source_report.message);
        return 1;
    }

    tir_status = pytyliki_tir_build_v1(
        &source_module, source_length, &typed_module, &tir_report);
    if (tir_status != PYTYLIKI_TIR_OK) {
        (void)fprintf(stderr, "%s: typed IR %s at function %u instruction %u: %s\n",
                      source_path, pytyliki_tir_status_name_v1(tir_status),
                      tir_report.function_index, tir_report.instruction_index,
                      tir_report.message);
        return 1;
    }

    output = fopen(output_path, "wb");
    if (output == NULL) {
        (void)fprintf(stderr, "pytyliki-compile: cannot create '%s'\n", output_path);
        return 2;
    }
    backend_status = pytyliki_dabi64_emit_asm_v1(
        &typed_module, output, &backend_report);
    if (backend_status != PYTYLIKI_DABI64_OK) {
        (void)fprintf(stderr,
                      "pytyliki-compile: DABI64 backend %s at function %u instruction %u: %s\n",
                      pytyliki_dabi64_status_name_v1(backend_status),
                      backend_report.function_index, backend_report.instruction_index,
                      backend_report.message);
        (void)fclose(output);
        return 1;
    }
    {
        const int flush_status = fflush(output);
        const int close_status = fclose(output);
        if (flush_status != 0 || close_status != 0) {
            (void)fprintf(stderr, "pytyliki-compile: failed to finish '%s'\\n", output_path);
            return 2;
        }
    }

    (void)printf("Pytyliki Core v1: %s\n", typed_module.module_name);
    (void)printf("typed functions=%u instructions=%u\n",
                 typed_module.function_count, typed_module.instruction_count);
    (void)printf("target=x86_64 abi=DABI64-v1 output=%s\n", output_path);
    (void)puts("backend subset: pure scalar i64 arithmetic; assemble the .S output for an ELF64 object");
    (void)puts("no syscalls, device access or runtime capabilities are emitted");
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 4 || strcmp(argv[1], "--emit-dabi64-asm") != 0) {
        (void)fprintf(stderr,
                      "usage: pytyliki-compile --emit-dabi64-asm <source.ptl> <output.S>\n");
        return 2;
    }
    return compile_source(argv[2], argv[3]);
}
