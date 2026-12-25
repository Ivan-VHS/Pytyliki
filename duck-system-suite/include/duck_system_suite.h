#ifndef DUCK_SYSTEM_SUITE_H
#define DUCK_SYSTEM_SUITE_H
#include <stddef.h>
typedef struct {
    const char *id;
    const char *name;
    const char *category;
    const char *description;
    const char *maturity;
    const char *handler;
    const char *dak_command;
} duck_system_program;
size_t duck_system_program_count(void);
const duck_system_program *duck_system_program_at(size_t index);
const duck_system_program *duck_system_program_find(const char *id);
int duck_system_program_run(const duck_system_program *program, int argc, char **argv);
#endif
