#include "duck_system_suite.h"
#include <stdio.h>
#include <string.h>

static void usage(FILE *out)
{
    fputs("Pytyliki Duck System Suite\n"
          "Usage:\n"
          "  pytyliki-duck-system list [--category ID] [--status STATE]\n"
          "  pytyliki-duck-system info PROGRAM_ID\n"
          "  pytyliki-duck-system run PROGRAM_ID [ARG ...]\n"
          "  pytyliki-duck-system version\n"
          "Specified entries are not executable. Delegated entries remain Duck-owned.\n", out);
}

int main(int argc, char **argv)
{
    if (argc < 2 || strcmp(argv[1], "help") == 0 || strcmp(argv[1], "--help") == 0) {
        usage(stdout); return 0;
    }
    if (strcmp(argv[1], "version") == 0)
        return duck_system_program_run(duck_system_program_find("duck-system-version"), 0, NULL);
    if (strcmp(argv[1], "list") == 0) {
        const char *category = NULL, *status = NULL;
        size_t i;
        for (i = 2u; i < (size_t)argc; ++i) {
            if (strcmp(argv[i], "--category") == 0 && i + 1u < (size_t)argc) category = argv[++i];
            else if (strcmp(argv[i], "--status") == 0 && i + 1u < (size_t)argc) status = argv[++i];
            else { usage(stderr); return 64; }
        }
        printf("%-42s %-14s %-12s %s\n", "PROGRAM ID", "MATURITY", "CATEGORY", "NAME");
        for (i = 0u; i < duck_system_program_count(); ++i) {
            const duck_system_program *p = duck_system_program_at(i);
            if (category && strcmp(category, p->category) != 0) continue;
            if (status && strcmp(status, p->maturity) != 0) continue;
            printf("%-42s %-14s %-12s %s\n", p->id, p->maturity, p->category, p->name);
        }
        printf("catalogue entries: %u\n", (unsigned)duck_system_program_count());
        return 0;
    }
    if (strcmp(argv[1], "info") == 0) {
        const duck_system_program *p;
        if (argc != 3) { usage(stderr); return 64; }
        p = duck_system_program_find(argv[2]);
        if (!p) { fprintf(stderr, "unknown program ID: %s\n", argv[2]); return 64; }
        printf("id: %s\nname: %s\ncategory: %s\nmaturity: %s\ndescription: %s\n",
               p->id, p->name, p->category, p->maturity, p->description);
        if (p->dak_command) printf("delegated_command: dak-tools %s\n", p->dak_command);
        return 0;
    }
    if (strcmp(argv[1], "run") == 0) {
        const duck_system_program *p;
        if (argc < 3) { usage(stderr); return 64; }
        p = duck_system_program_find(argv[2]);
        if (!p) { fprintf(stderr, "unknown program ID: %s\n", argv[2]); return 64; }
        return duck_system_program_run(p, argc - 3, argv + 3);
    }
    usage(stderr);
    return 64;
}
