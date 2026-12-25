#include "duck_system_suite.h"
#include <string.h>
static const duck_system_program programs[] = {
#include "catalog_generated.inc"
};
size_t duck_system_program_count(void)
{
    return sizeof programs / sizeof programs[0];
}
const duck_system_program *duck_system_program_at(size_t index)
{
    return index < duck_system_program_count() ? &programs[index] : NULL;
}
const duck_system_program *duck_system_program_find(const char *id)
{
    size_t index;
    if (id == NULL || id[0] == '\0') return NULL;
    for (index = 0u; index < duck_system_program_count(); ++index) {
        if (strcmp(programs[index].id, id) == 0) return &programs[index];
    }
    return NULL;
}
