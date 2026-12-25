#include "pytyliki_ir.h"
#include "pytyliki_source.h"

#include <stdio.h>
#include <string.h>

static char source_buffer[PYTYLIKI_SOURCE_MAX_BYTES + 1u];
static char ir_buffer[PYTYLIKI_IR_MAX_OUTPUT_BYTES];
static pytyliki_source_module_v1 source_module;

static int read_source(const char *path, size_t *length) {
    FILE *input = fopen(path, "rb");
    size_t count;
    if (input == NULL) return 0;
    count = fread(source_buffer, 1u, sizeof(source_buffer), input);
    if (ferror(input) != 0) {
        (void)fclose(input);
        return 0;
    }
    if (fclose(input) != 0) return 0;
    if (count > PYTYLIKI_SOURCE_MAX_BYTES) return -1;
    source_buffer[count] = '\0';
    *length = count;
    return 1;
}

static int write_ir(const char *path, const char *text, size_t length) {
    FILE *output = fopen(path, "wb");
    int ok;
    if (output == NULL) return 0;
    ok = fwrite(text, 1u, length, output) == length;
    if (fclose(output) != 0) ok = 0;
    return ok;
}

static void print_usage(const char *program) {
    (void)fprintf(stderr,
        "usage: %s <check|ir> <file.ptl> [-o output]\n", program);
}

int main(int argc, char **argv) {
    const char *command;
    const char *source_path;
    const char *output_path = NULL;
    size_t source_length = 0u;
    pytyliki_source_report_v1 source_report;
    pytyliki_source_status_v1 source_status;
    int read_status;

    if (argc < 3 || argc > 5) {
        print_usage(argv[0]);
        return 2;
    }
    command = argv[1];
    source_path = argv[2];
    if (argc == 5) {
        if (strcmp(argv[3], "-o") != 0) {
            print_usage(argv[0]);
            return 2;
        }
        output_path = argv[4];
    } else if (argc == 4) {
        print_usage(argv[0]);
        return 2;
    }
    if (strcmp(command, "check") != 0 && strcmp(command, "ir") != 0) {
        print_usage(argv[0]);
        return 2;
    }
    if (strcmp(command, "check") == 0 && output_path != NULL) {
        print_usage(argv[0]);
        return 2;
    }

    read_status = read_source(source_path, &source_length);
    if (read_status == 0) {
        (void)fprintf(stderr, "PYT-CLI-E0001: cannot read %s\n", source_path);
        return 3;
    }
    if (read_status < 0) {
        (void)fprintf(stderr, "PYT-CLI-E0002: source exceeds %u bytes\n",
                      PYTYLIKI_SOURCE_MAX_BYTES);
        return 3;
    }

    source_status = pytyliki_source_parse_v1(
        source_buffer, source_length, &source_module, &source_report);
    if (source_status != PYTYLIKI_SOURCE_OK) {
        (void)fprintf(stderr, "%s at %u:%u: %s\n",
            pytyliki_source_status_code_v1(source_status),
            source_report.line, source_report.column, source_report.message);
        return 4;
    }

    if (strcmp(command, "check") == 0) {
        (void)printf("OK: %s (%u functions, %u operations)\n",
            source_module.module_name, source_module.function_count,
            source_module.operation_count);
        return 0;
    }

    {
        pytyliki_ir_report_v1 ir_report;
        pytyliki_ir_status_v1 ir_status = pytyliki_ir_emit_v1(
            &source_module, ir_buffer, sizeof(ir_buffer), &ir_report);
        if (ir_status != PYTYLIKI_IR_OK) {
            (void)fprintf(stderr, "%s: %s\n",
                pytyliki_ir_status_code_v1(ir_status), ir_report.message);
            return 5;
        }
        if (output_path != NULL) {
            if (!write_ir(output_path, ir_buffer, ir_report.bytes_written)) {
                (void)fprintf(stderr,
                    "PYT-CLI-E0003: cannot write %s\n", output_path);
                return 6;
            }
            (void)printf("WROTE: %s (%zu bytes)\n",
                         output_path, ir_report.bytes_written);
        } else if (fwrite(ir_buffer, 1u, ir_report.bytes_written, stdout) !=
                   ir_report.bytes_written) {
            (void)fprintf(stderr, "PYT-CLI-E0004: stdout write failed\n");
            return 6;
        }
    }
    return 0;
}
