#include "pytyliki/system_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int read_file(const char *path, uint8_t **data, size_t *length)
{
    FILE *file;
    long size;
    uint8_t *buffer;
    if (path == NULL || data == NULL || length == NULL) return 0;
    *data = NULL;
    *length = 0u;
    file = fopen(path, "rb");
    if (file == NULL) { fprintf(stderr, "cannot open input file\n"); return 0; }
    if (fseek(file, 0L, SEEK_END) != 0) { fclose(file); return 0; }
    size = ftell(file);
    if (size < 0L || (unsigned long)size > (unsigned long)PT_SYSTEM_TOOL_MAX_INPUT) {
        fclose(file);
        fprintf(stderr, "input exceeds 16 MiB limit\n");
        return 0;
    }
    if (fseek(file, 0L, SEEK_SET) != 0) { fclose(file); return 0; }
    buffer = (uint8_t *)malloc((size_t)size + 1u);
    if (buffer == NULL) { fclose(file); return 0; }
    if (fread(buffer, 1u, (size_t)size, file) != (size_t)size) { free(buffer); fclose(file); return 0; }
    if (fclose(file) != 0) { free(buffer); return 0; }
    buffer[(size_t)size] = 0u;
    *data = buffer;
    *length = (size_t)size;
    return 1;
}

static void print_usage(void)
{
    puts("Pytyliki System Tools v1 (read-only bootstrap)");
    puts("  list [domain]");
    puts("  show <slug>");
    puts("  verify");
    puts("  text-stats <file>");
    puts("  utf8-check <file>");
    puts("  crc32 <file>");
    puts("  hex-dump <file>");
    puts("  normalize-path <path>");
}

int main(int argc, char **argv)
{
    size_t index;
    if (argc < 2) { print_usage(); return 2; }
    if (strcmp(argv[1], "list") == 0) {
        const char *domain = argc > 2 ? argv[2] : NULL;
        for (index = 0u; index < pt_system_program_count(); ++index) {
            const pt_system_program *program = pt_system_program_at(index);
            if (domain == NULL || strcmp(domain, program->domain) == 0)
                printf("%s\t%s\t%s\t%s\n", program->id, program->slug, program->domain, program->maturity_status);
        }
        return 0;
    }
    if (strcmp(argv[1], "show") == 0 && argc == 3) {
        const pt_system_program *program = pt_system_program_find(argv[2]);
        if (program == NULL) { fprintf(stderr, "unknown program\n"); return 3; }
        printf("id: %s\nname: %s\nslug: %s\ndomain: %s\nstatus: %s\nsummary: %s\n",
            program->id, program->name, program->slug, program->domain, program->maturity_status, program->summary);
        return 0;
    }
    if (strcmp(argv[1], "verify") == 0) {
        if (!pt_system_program_catalog_validate()) { fputs("catalog validation failed\n", stderr); return 4; }
        printf("valid: %zu unique system program descriptors\n", pt_system_program_count());
        return 0;
    }
    if (strcmp(argv[1], "normalize-path") == 0 && argc == 3) {
        char output[4096];
        if (!pt_system_path_normalize(argv[2], output, sizeof(output))) { fputs("path rejected\n", stderr); return 5; }
        puts(output);
        return 0;
    }
    if ((strcmp(argv[1], "text-stats") == 0 || strcmp(argv[1], "utf8-check") == 0 ||
         strcmp(argv[1], "crc32") == 0 || strcmp(argv[1], "hex-dump") == 0) && argc == 3) {
        uint8_t *data = NULL;
        size_t length = 0u;
        if (!read_file(argv[2], &data, &length)) return 6;
        if (strcmp(argv[1], "text-stats") == 0) {
            pt_text_stats stats;
            if (!pt_system_text_measure(data, length, &stats)) { free(data); return 7; }
            printf("bytes=%zu lines=%zu words=%zu longest_line=%zu\n", stats.bytes, stats.lines, stats.words, stats.longest_line);
        } else if (strcmp(argv[1], "utf8-check") == 0) {
            size_t offset = 0u;
            if (!pt_system_utf8_validate(data, length, &offset)) {
                fprintf(stderr, "invalid UTF-8 at byte %zu\n", offset);
                free(data);
                return 8;
            }
            puts("valid UTF-8");
        } else if (strcmp(argv[1], "crc32") == 0) {
            printf("%08x  %s\n", (unsigned)pt_system_crc32(data, length), argv[2]);
        } else {
            size_t dump_capacity = (length / 16u + 1u) * 96u + 1u;
            char *dump = (char *)malloc(dump_capacity);
            if (dump == NULL || !pt_system_hex_dump(data, length, dump, dump_capacity)) {
                free(dump);
                free(data);
                return 9;
            }
            fputs(dump, stdout);
            free(dump);
        }
        free(data);
        return 0;
    }
    print_usage();
    return 2;
}
