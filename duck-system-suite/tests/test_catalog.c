#include "duck_system_suite.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    size_t i, native = 0u, delegated = 0u, specified = 0u;
    assert(duck_system_program_count() == 563u);
    assert(duck_system_program_find("duck-hardware-cpu-inspect") != NULL);
    assert(duck_system_program_find("duck-filesystem-file-hash") != NULL);
    assert(duck_system_program_find("duck-tool-sysmon-pulse") != NULL);
    assert(duck_system_program_find("duck-system-version") != NULL);
    assert(duck_system_program_find("not-a-real-program") == NULL);
    assert(duck_system_program_at(563u) == NULL);
    for (i = 0u; i < duck_system_program_count(); ++i) {
        const duck_system_program *p = duck_system_program_at(i);
        size_t j;
        assert(p && p->id && p->id[0] && p->description && p->description[0]);
        for (j = i + 1u; j < duck_system_program_count(); ++j)
            assert(strcmp(p->id, duck_system_program_at(j)->id) != 0);
        if (strcmp(p->maturity, "implemented") == 0) { assert(p->handler); ++native; }
        else if (strcmp(p->maturity, "delegated") == 0) { assert(p->dak_command); ++delegated; }
        else { assert(strcmp(p->maturity, "specified") == 0); ++specified; }
    }
    assert(native == 17u && delegated == 17u && specified == 529u);
    puts("Duck System Suite catalogue tests passed (563 stable IDs).");
    return 0;
}
