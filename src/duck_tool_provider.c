#include "duck_tool_provider.h"
#include <string.h>

#define PROFILE_OUTPUT_LIMIT (UINT64_C(64) * 1024u)
#define TOPOLOGY_OUTPUT_LIMIT (UINT64_C(1024) * 1024u)
#define STATS_OUTPUT_LIMIT (UINT64_C(64) * 1024u)

static const pl_duck_tool_definition g_tools[] = {
    {"DKSYS-0065", "pytyliki-workbench-cli", "--profile", "--json",
     "system.scheduler.read", 3u, PROFILE_OUTPUT_LIMIT},
    {"DKSYS-0063", "pytyliki-topology", "--json", NULL,
     "system.scheduler.read", 2u, TOPOLOGY_OUTPUT_LIMIT},
    {"DKSYS-0389", "pytyliki-benchstats", NULL, NULL,
     "system.diagnostics.read", 2u, STATS_OUTPUT_LIMIT}
};

static const pl_duck_tool_definition *find_tool(const char *id) {
    size_t i;
    if (id == NULL || id[0] == '\0') return NULL;
    for (i = 0u; i < sizeof(g_tools) / sizeof(g_tools[0]); ++i)
        if (strcmp(g_tools[i].id, id) == 0) return &g_tools[i];
    return NULL;
}

static int grant_present(const char *required,
                         const char *const grants[], size_t grant_count) {
    size_t i;
    if (required == NULL || grants == NULL) return 0;
    for (i = 0u; i < grant_count; ++i)
        if (grants[i] != NULL && strcmp(grants[i], required) == 0) return 1;
    return 0;
}

static int sample_argument_valid(const char *text) {
    size_t length = 0u;
    int saw_digit = 0;
    int previous_comma = 1;
    if (text == NULL || text[0] == '\0') return 0;
    while (text[length] != '\0') {
        const unsigned char ch = (unsigned char)text[length];
        if (length >= PL_DUCK_TOOL_MAX_ARGUMENT_BYTES) return 0;
        if (ch >= '0' && ch <= '9') {
            saw_digit = 1;
            previous_comma = 0;
        } else if (ch == '.' || ch == 'e' || ch == 'E' || ch == '+') {
            previous_comma = 0;
        } else if (ch == '-') {
            if (length == 0u ||
                (text[length - 1u] != 'e' && text[length - 1u] != 'E'))
                return 0;
            previous_comma = 0;
        } else if (ch == ',') {
            if (previous_comma || !saw_digit) return 0;
            previous_comma = 1;
            saw_digit = 0;
        } else {
            return 0;
        }
        ++length;
    }
    return saw_digit && !previous_comma;
}

const pl_duck_tool_definition *pl_duck_tool_catalog(size_t *count) {
    if (count == NULL) return NULL;
    *count = sizeof(g_tools) / sizeof(g_tools[0]);
    return g_tools;
}

pl_duck_tool_status pl_duck_tool_admit(
    const char *id, const char *const argv[], size_t argument_count,
    const char *const grants[], size_t grant_count, int caller_running,
    uint64_t output_limit) {
    const pl_duck_tool_definition *tool;
    if (id == NULL || argv == NULL) return PL_DUCK_TOOL_INVALID_ARGUMENT;
    tool = find_tool(id);
    if (tool == NULL) return PL_DUCK_TOOL_UNKNOWN_ID;
    if (argument_count != tool->argument_count || argv[0] == NULL ||
        strcmp(argv[0], tool->executable) != 0)
        return PL_DUCK_TOOL_INVALID_ARGV;
    if (tool->fixed_argument != NULL &&
        (argv[1] == NULL || strcmp(argv[1], tool->fixed_argument) != 0))
        return PL_DUCK_TOOL_INVALID_ARGV;
    if (tool->fixed_argument_2 != NULL &&
        (argv[2] == NULL || strcmp(argv[2], tool->fixed_argument_2) != 0))
        return PL_DUCK_TOOL_INVALID_ARGV;
    if (tool->fixed_argument == NULL && tool->fixed_argument_2 == NULL &&
        !sample_argument_valid(argv[1]))
        return PL_DUCK_TOOL_INVALID_ARGV;
    if (!caller_running) return PL_DUCK_TOOL_CALLER_NOT_RUNNING;
    if (!grant_present(tool->required_capability, grants, grant_count))
        return PL_DUCK_TOOL_CAPABILITY_DENIED;
    if (output_limit == 0u || output_limit > tool->maximum_output_bytes)
        return PL_DUCK_TOOL_OUTPUT_LIMIT;
    return PL_DUCK_TOOL_OK;
}

const char *pl_duck_tool_status_name(pl_duck_tool_status status) {
    switch (status) {
        case PL_DUCK_TOOL_OK: return "ok";
        case PL_DUCK_TOOL_INVALID_ARGUMENT: return "invalid-argument";
        case PL_DUCK_TOOL_UNKNOWN_ID: return "unknown-id";
        case PL_DUCK_TOOL_INVALID_ARGV: return "invalid-argv";
        case PL_DUCK_TOOL_CALLER_NOT_RUNNING: return "caller-not-running";
        case PL_DUCK_TOOL_CAPABILITY_DENIED: return "capability-denied";
        case PL_DUCK_TOOL_OUTPUT_LIMIT: return "output-limit";
        default: return "unknown-status";
    }
}
