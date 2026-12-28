#include "duck_tool_provider.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    const pl_duck_tool_definition *catalog = NULL;
    size_t count = 0u;
    const char *profile[] = {"pytyliki-workbench-cli", "--profile", "--json"};
    const char *topology[] = {"pytyliki-topology", "--json"};
    const char *stats[] = {"pytyliki-benchstats", "1,2.5,3e1"};
    const char *bad_stats[] = {"pytyliki-benchstats", "1,2;touch"};
    const char *scheduler[] = {"system.scheduler.read"};
    const char *diagnostics[] = {"system.diagnostics.read"};

    catalog = pl_duck_tool_catalog(&count);
    assert(catalog != NULL && count == 3u);
    assert(catalog[0].argument_count == 3u);
    assert(catalog[1].maximum_output_bytes == UINT64_C(1048576));
    assert(catalog[2].fixed_argument == NULL);
    assert(pl_duck_tool_catalog(NULL) == NULL);

    assert(pl_duck_tool_admit("DKSYS-0065", profile, 3u, scheduler, 1u, 1, 32768u) == PL_DUCK_TOOL_OK);
    assert(pl_duck_tool_admit("DKSYS-0065", profile, 3u, NULL, 0u, 1, 32768u) == PL_DUCK_TOOL_CAPABILITY_DENIED);
    assert(pl_duck_tool_admit("DKSYS-0065", profile, 3u, scheduler, 1u, 0, 32768u) == PL_DUCK_TOOL_CALLER_NOT_RUNNING);
    assert(pl_duck_tool_admit("DKSYS-0065", profile, 3u, scheduler, 1u, 1, 1048576u) == PL_DUCK_TOOL_OUTPUT_LIMIT);

    assert(pl_duck_tool_admit("DKSYS-0063", topology, 2u, scheduler, 1u, 1, 1048576u) == PL_DUCK_TOOL_OK);
    assert(pl_duck_tool_admit("DKSYS-0063", profile, 3u, scheduler, 1u, 1, 4096u) == PL_DUCK_TOOL_INVALID_ARGV);

    assert(pl_duck_tool_admit("DKSYS-0389", stats, 2u, diagnostics, 1u, 1, 16384u) == PL_DUCK_TOOL_OK);
    assert(pl_duck_tool_admit("DKSYS-0389", bad_stats, 2u, diagnostics, 1u, 1, 16384u) == PL_DUCK_TOOL_INVALID_ARGV);
    assert(pl_duck_tool_admit("DKSYS-0389", stats, 2u, diagnostics, 1u, 1, 0u) == PL_DUCK_TOOL_OUTPUT_LIMIT);
    assert(pl_duck_tool_admit("DKSYS-9999", profile, 3u, scheduler, 1u, 1, 1024u) == PL_DUCK_TOOL_UNKNOWN_ID);
    assert(pl_duck_tool_admit(NULL, profile, 3u, scheduler, 1u, 1, 1024u) == PL_DUCK_TOOL_INVALID_ARGUMENT);

    puts("Duck system-tool provider admission tests: passed");
    return 0;
}
