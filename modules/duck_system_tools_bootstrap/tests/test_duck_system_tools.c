#include <pytyliki/duck_system_tools.h>

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define OUTPUT_CAPACITY 65536u

typedef struct output_buffer {
    char bytes[OUTPUT_CAPACITY];
    size_t length;
} output_buffer;

static size_t append_output(void *context, const char *bytes, size_t length) {
    output_buffer *buffer = (output_buffer *)context;
    if (buffer == NULL || bytes == NULL ||
        length > sizeof(buffer->bytes) - buffer->length)
        return SIZE_MAX;
    memcpy(buffer->bytes + buffer->length, bytes, length);
    buffer->length += length;
    return length;
}

static int has_text(const output_buffer *buffer, const char *text) {
    size_t index;
    const size_t text_length = strlen(text);
    if (text_length == 0u || text_length > buffer->length) return 0;
    for (index = 0u; index <= buffer->length - text_length; ++index) {
        if (memcmp(buffer->bytes + index, text, text_length) == 0) return 1;
    }
    return 0;
}

static size_t reject_output(void *context, const char *bytes, size_t length) {
    (void)context;
    (void)bytes;
    (void)length;
    return SIZE_MAX;
}

static void run_probe(const char *program_id) {
    output_buffer buffer = {{0}, 0u};
    pl_duck_system_tools_writer_v1 writer = {&buffer, append_output};
    pl_duck_system_tools_report_v1 report;
    pl_duck_system_tools_status_v1 status = pl_duck_system_tools_dispatch_v1(
        program_id, 0u, NULL, &writer, &report);
#if defined(__linux__)
    assert(status == PL_DUCK_SYSTEM_TOOLS_OK);
    assert(report.struct_size == (uint32_t)sizeof(report));
    assert(report.status == (uint32_t)PL_DUCK_SYSTEM_TOOLS_OK);
    assert(buffer.length > 0u);
    assert(has_text(&buffer, "duck.system-provider-result.v1") ||
           strcmp(program_id, "DKSYS-0199") == 0 ||
           strcmp(program_id, "DKSYS-0209") == 0);
    assert(has_text(&buffer, program_id));
#else
    assert(status == PL_DUCK_SYSTEM_TOOLS_UNSUPPORTED_PLATFORM);
#endif
}

int main(void) {
    static const char *const expected_ids[] = {
        "DKSYS-0025", "DKSYS-0041", "DKSYS-0057", "DKSYS-0063",
        "DKSYS-0085", "DKSYS-0109", "DKSYS-0141", "DKSYS-0199",
        "DKSYS-0203", "DKSYS-0209", "DKSYS-0265", "DKSYS-0361",
        "DKSYS-0531", "DKSYS-0533"
    };
    static const char *const expected_names[] = {
        "process-registry-inspect", "process-descriptor-table-inspect",
        "scheduler-run-queue-inspect", "scheduler-cpu-topology-inspect",
        "memory-virtual-map-inspect", "filesystem-mount-table-inspect",
        "storage-block-devices-inspect", "network-interface-inspect",
        "network-route-inspect", "network-socket-table-inspect",
        "identity-user-account-inspect", "diagnostics-system-snapshot-inspect",
        "locale-clock-source-inspect", "locale-monotonic-clock-inspect"
    };
    static const char *const expected_capabilities[] = {
        "system.process.read", "system.process.read",
        "system.scheduler.read", "system.scheduler.read",
        "system.memory.read", "system.filesystem.read",
        "system.storage.read", "system.network.read", "system.network.read",
        "system.network.read", "system.identity.read", "system.diagnostics.read",
        "system.locale.read", "system.locale.read"
    };
    size_t index;

    assert(pl_duck_system_tools_count_v1() == 14u);
    for (index = 0u; index < pl_duck_system_tools_count_v1(); ++index) {
        const pl_duck_system_tool_descriptor_v1 *tool =
            pl_duck_system_tools_at_v1(index);
        size_t other;
        assert(tool != NULL);
        assert(tool->abi_version == PL_DUCK_SYSTEM_TOOLS_ABI_V1);
        assert(tool->effects == PL_DUCK_SYSTEM_TOOL_EFFECT_READ);
        assert(tool->target_mask == PL_DUCK_SYSTEM_TOOL_TARGET_LINUX);
        assert(strcmp(tool->maturity, "bootstrap-host-probe") == 0);
        assert(strcmp(tool->program_id, expected_ids[index]) == 0);
        assert(strcmp(tool->name, expected_names[index]) == 0);
        assert(strcmp(tool->required_capability, expected_capabilities[index]) == 0);
        assert(pl_duck_system_tools_find_v1(tool->program_id) == tool);
        for (other = index + 1u; other < pl_duck_system_tools_count_v1(); ++other) {
            const pl_duck_system_tool_descriptor_v1 *next =
                pl_duck_system_tools_at_v1(other);
            assert(next != NULL);
            assert(strcmp(tool->program_id, next->program_id) != 0);
            assert(strcmp(tool->name, next->name) != 0);
        }
    }
    assert(pl_duck_system_tools_at_v1(14u) == NULL);
    assert(pl_duck_system_tools_find_v1("DKSYS-0001") == NULL);
    assert(pl_duck_system_tools_find_v1(NULL) == NULL);
    assert(pl_duck_system_tools_find_v1("DKSYS-0563") == NULL);
    assert(pl_duck_system_tools_find_v1("DKSYS-0001") == NULL);

    {
        output_buffer buffer = {{0}, 0u};
        pl_duck_system_tools_writer_v1 writer = {&buffer, append_output};
        pl_duck_system_tools_report_v1 report;
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-0001", 0u, NULL, &writer, &report)
            == PL_DUCK_SYSTEM_TOOLS_PROVIDER_UNAVAILABLE);
        assert(pl_duck_system_tools_dispatch_v1(
            "NOT-A-PROGRAM", 0u, NULL, &writer, &report)
            == PL_DUCK_SYSTEM_TOOLS_NOT_FOUND);
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-9999", 0u, NULL, &writer, &report)
            == PL_DUCK_SYSTEM_TOOLS_NOT_FOUND);
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-0563", 0u, NULL, &writer, &report)
            == PL_DUCK_SYSTEM_TOOLS_PROVIDER_UNAVAILABLE);
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-0025", 1u, (const char *const[]){"unexpected"},
            &writer, &report) == PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-0025", 0u, NULL, NULL, &report)
            == PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
        assert(pl_duck_system_tools_dispatch_v1(
            "DKSYS-0025", 1u, (const char *const[]){""},
            &writer, &report) == PL_DUCK_SYSTEM_TOOLS_INVALID_ARGUMENT);
        {
            pl_duck_system_tools_writer_v1 failing_writer = {NULL, reject_output};
            assert(pl_duck_system_tools_dispatch_v1(
                "DKSYS-0025", 0u, NULL, &failing_writer, &report)
                == PL_DUCK_SYSTEM_TOOLS_OUTPUT_ERROR);
        }
        assert(strcmp(pl_duck_system_tools_status_code_v1(
            PL_DUCK_SYSTEM_TOOLS_PROVIDER_UNAVAILABLE), "PYT-DUCK-SYS-0004") == 0);
    }

    run_probe("DKSYS-0025");
    run_probe("DKSYS-0041");
    run_probe("DKSYS-0057");
    run_probe("DKSYS-0063");
    run_probe("DKSYS-0085");
    run_probe("DKSYS-0109");
    run_probe("DKSYS-0141");
    run_probe("DKSYS-0199");
    run_probe("DKSYS-0203");
    run_probe("DKSYS-0209");
    run_probe("DKSYS-0265");
    run_probe("DKSYS-0361");
    run_probe("DKSYS-0531");
    run_probe("DKSYS-0533");

    return 0;
}
