#include <pytyliki/duck_system_tools.h>

#include <stdio.h>
#include <string.h>

static size_t stdout_write(void *context, const char *bytes, size_t length) {
    FILE *stream = (FILE *)context;
    size_t written = fwrite(bytes, 1u, length, stream);
    return ferror(stream) ? SIZE_MAX : written;
}

static int print_catalog(void) {
    size_t index;
    const size_t count = pl_duck_system_tools_count_v1();
    (void)printf("schema=%s\n", PL_DUCK_SYSTEM_TOOLS_CATALOG_SCHEMA);
    (void)printf("upstream_catalog_count=%u native_bootstrap_handlers=%zu\n",
                 (unsigned)PL_DUCK_SYSTEM_TOOLS_UPSTREAM_CATALOG_COUNT, count);
    for (index = 0u; index < count; ++index) {
        const pl_duck_system_tool_descriptor_v1 *tool =
            pl_duck_system_tools_at_v1(index);
        if (tool == NULL) return 1;
        (void)printf("%s\t%s\t%s\t%s\n", tool->program_id, tool->name,
                     tool->required_capability, tool->maturity);
    }
    return ferror(stdout) ? 1 : 0;
}

int main(int argc, char **argv) {
    pl_duck_system_tools_writer_v1 writer;
    pl_duck_system_tools_report_v1 report;
    pl_duck_system_tools_status_v1 status;

    if (argc == 2 && strcmp(argv[1], "--catalog") == 0)
        return print_catalog();
    if (argc != 3 || strcmp(argv[1], "--run") != 0) {
        (void)fprintf(stderr,
            "usage: pytyliki-duck-system-tools-bootstrap --catalog | --run DKSYS-NNNN\n");
        return 2;
    }
    writer.context = stdout;
    writer.write = stdout_write;
    status = pl_duck_system_tools_dispatch_v1(argv[2], 0u, NULL,
                                               &writer, &report);
    if (status != PL_DUCK_SYSTEM_TOOLS_OK) {
        (void)fprintf(stderr, "%s: %s\n",
            pl_duck_system_tools_status_code_v1(status), argv[2]);
        return (int)status + 1;
    }
    return 0;
}
