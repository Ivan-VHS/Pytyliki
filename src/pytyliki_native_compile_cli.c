#include "pytyliki_native_compiler.h"

#include <stdio.h>
#include <string.h>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/stat.h>
#endif

#define PYTYLIKI_CLI_ARENA_BYTES (UINT32_C(1024) * UINT32_C(1024))
#define PYTYLIKI_CLI_OUTPUT_BYTES (UINT32_C(64) * UINT32_C(1024))

static uint8_t arena_memory[PYTYLIKI_CLI_ARENA_BYTES];
static uint8_t output_memory[PYTYLIKI_CLI_OUTPUT_BYTES];
static char source_memory[PYTYLIKI_SOURCE_MAX_BYTES + 1u];

static void print_usage(const char *program) {
    fprintf(stderr,
            "Usage: %s --abi sysv|win64 --format raw|elf64|coff64 "
            "[-ibt] -o OUTPUT INPUT.ptl\n"
            "       format: raw | elf64 | coff64 | elf-exe\n",
            program);
}

static int read_source(const char *path, size_t *length) {
    FILE *file = fopen(path, "rb");
    size_t count;
    if (file == NULL) {
        fprintf(stderr, "cannot open source: %s\n", path);
        return 0;
    }
    count = fread(source_memory, 1u, sizeof(source_memory), file);
    if (ferror(file)) {
        fprintf(stderr, "cannot read source: %s\n", path);
        (void)fclose(file);
        return 0;
    }
    if (fclose(file) != 0) {
        fprintf(stderr, "cannot close source: %s\n", path);
        return 0;
    }
    if (count > PYTYLIKI_SOURCE_MAX_BYTES) {
        fprintf(stderr, "source exceeds the %u-byte v1 limit\n",
                (unsigned)PYTYLIKI_SOURCE_MAX_BYTES);
        return 0;
    }
    *length = count;
    return 1;
}

static int write_output(const char *path, const pytyliki_native_buffer_v1 *output) {
    FILE *file = fopen(path, "wb");
    size_t written;
    if (file == NULL) {
        fprintf(stderr, "cannot create output: %s\n", path);
        return 0;
    }
    written = fwrite(output->data, 1u, output->size, file);
    {
        int close_status = fclose(file);
        if (written != output->size || close_status != 0) {
            fprintf(stderr, "cannot write output: %s\n", path);
            return 0;
        }
    }
    return 1;
}

int main(int argc, char **argv) {
    pytyliki_native_options_v1 options = {0u, 0u, 0u};
    pytyliki_native_arena_v1 arena = {
        arena_memory, (uint32_t)sizeof(arena_memory), 0u
    };
    pytyliki_native_buffer_v1 output = {
        output_memory, (uint32_t)sizeof(output_memory), 0u
    };
    pytyliki_native_report_v1 report;
    const char *output_path = NULL;
    const char *input_path = NULL;
    size_t source_length = 0u;
    int have_abi = 0;
    int have_format = 0;
    int executable_format = 0;
    int i;
    pytyliki_native_status_v1 status;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--abi") == 0 && i + 1 < argc) {
            const char *value = argv[++i];
            if (strcmp(value, "sysv") == 0)
                options.abi_kind = PYTYLIKI_NATIVE_ABI_SYSV_AMD64;
            else if (strcmp(value, "win64") == 0)
                options.abi_kind = PYTYLIKI_NATIVE_ABI_WIN64;
            else {
                fprintf(stderr, "unsupported ABI: %s\n", value);
                return 2;
            }
            have_abi = 1;
        } else if (strcmp(argv[i], "--format") == 0 && i + 1 < argc) {
            const char *value = argv[++i];
            if (strcmp(value, "raw") == 0)
                options.object_kind = PYTYLIKI_NATIVE_OBJECT_RAW;
            else if (strcmp(value, "elf64") == 0)
                options.object_kind = PYTYLIKI_NATIVE_OBJECT_ELF64;
            else if (strcmp(value, "coff64") == 0)
                options.object_kind = PYTYLIKI_NATIVE_OBJECT_COFF64;
            else if (strcmp(value, "elf-exe") == 0) {
                options.object_kind = PYTYLIKI_NATIVE_OBJECT_RAW;
                executable_format = 1;
            } else {
                fprintf(stderr, "unsupported object format: %s\n", value);
                return 2;
            }
            have_format = 1;
        } else if (strcmp(argv[i], "-ibt") == 0) {
            options.enable_ibt = 1u;
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_path = argv[++i];
        } else if (argv[i][0] == '-') {
            print_usage(argv[0]);
            return 2;
        } else if (input_path == NULL) {
            input_path = argv[i];
        } else {
            print_usage(argv[0]);
            return 2;
        }
    }

    if (!have_abi || !have_format || output_path == NULL || input_path == NULL) {
        print_usage(argv[0]);
        return 2;
    }
    if ((options.object_kind == PYTYLIKI_NATIVE_OBJECT_ELF64 &&
         options.abi_kind != PYTYLIKI_NATIVE_ABI_SYSV_AMD64) ||
        (options.object_kind == PYTYLIKI_NATIVE_OBJECT_COFF64 &&
         options.abi_kind != PYTYLIKI_NATIVE_ABI_WIN64)) {
        fprintf(stderr, "object format and ABI must be paired (ELF64/SysV, COFF64/Win64)\n");
        return 2;
    }
    if (executable_format &&
        options.abi_kind != PYTYLIKI_NATIVE_ABI_SYSV_AMD64) {
        fprintf(stderr, "elf-exe requires the System V AMD64 ABI\n");
        return 2;
    }
    if (executable_format && options.enable_ibt != 0u) {
        fprintf(stderr, "elf-exe v1 does not advertise CET/IBT properties\\n");
        return 2;
    }
    if (!read_source(input_path, &source_length)) return 1;

    if (executable_format) {
        status = pytyliki_native_compile_executable_v1(
            source_memory, source_length, &arena, &output, &report);
    } else {
        status = pytyliki_native_compile_source_v1(
            source_memory, source_length, &options, &arena, &output, &report);
    }
    if (status != PYTYLIKI_NATIVE_OK) {
        fprintf(stderr, "%s: %s\n",
                pytyliki_native_status_code_v1(status), report.message);
        return 1;
    }
    if (!write_output(output_path, &output)) return 1;
#if defined(__unix__) || defined(__APPLE__)
    if (executable_format && chmod(output_path, 0755) != 0) {
        perror("cannot mark ELF executable");
        return 1;
    }
#endif
    printf("%s: wrote %u bytes (%s)\n",
           pytyliki_native_status_code_v1(status),
           (unsigned)output.size, output_path);
    return 0;
}
