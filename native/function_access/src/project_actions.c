#include "ivh/function_access.h"
#include "processor.h"
#include "cpu_suite.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int fa_project_action_available(const char *id)
{
    return id != NULL &&
        (strcmp(id, "cpu-profile") == 0 ||
         strcmp(id, "cpu-suite-pro-78") == 0 ||
         strcmp(id, "processor-benchmark") == 0);
}

fa_action_result fa_project_action(const char *id, const char *request,
                                   char *output, size_t output_capacity)
{
    (void)request;
    if (id == NULL || output == NULL || output_capacity == 0u) {
        return FA_ACTION_INVALID_ARGUMENT;
    }

    if (strcmp(id, "cpu-profile") == 0) {
        pl_processor_snapshot profile;
        if (pl_processor_scan(&profile) != 0) {
            (void)snprintf(output, output_capacity,
                "CPU capability scan failed or is unavailable on this host.");
            return FA_ACTION_FAILED;
        }
        (void)snprintf(output, output_capacity,
            "CPU: %s / %s\nVendor: %s\nLogical CPUs: %u\n"
            "Physical memory: %" PRIu64 " MiB\nAvailable memory: %" PRIu64 " MiB\n"
            "SSE2=%u SSE4.2=%u AVX=%u AVX2=%u AVX512F=%u AES=%u FMA=%u\n"
            "Read-only capability scan; no firmware, clock or device state changed.",
            profile.architecture, profile.base.model, profile.base.vendor,
            profile.base.logical_cpus, profile.physical_memory_mib,
            profile.available_memory_mib, profile.sse2, profile.sse42,
            profile.avx, profile.avx2, profile.avx512f, profile.aes, profile.fma);
        return FA_ACTION_OK;
    }

    if (strcmp(id, "cpu-suite-pro-78") == 0) {
        const pl_cpu_suite_module *modules = NULL;
        const size_t count = pl_cpu_suite_catalog(&modules);
        size_t index;
        size_t used;
        if (modules == NULL || count != PL_CPU_SUITE_MODULE_COUNT) {
            (void)snprintf(output, output_capacity,
                "CPU Suite registry validation failed: expected %u descriptors, got %zu.",
                (unsigned)PL_CPU_SUITE_MODULE_COUNT, count);
            return FA_ACTION_FAILED;
        }
        (void)snprintf(output, output_capacity,
            "CPU Suite Pro: %zu registered descriptors.\n", count);
        for (index = 0u; index < count && index < 78u; ++index) {
            used = strlen(output);
            if (used >= output_capacity) {
                return FA_ACTION_BUFFER_TOO_SMALL;
            }
            (void)snprintf(output + used, output_capacity - used,
                "%02u  %-36s  %s\n", (unsigned)modules[index].id,
                modules[index].name,
                pl_cpu_suite_domain_name(modules[index].domain));
        }
        (void)snprintf(output + strlen(output),
            output_capacity - strlen(output),
            "Descriptors are catalogue entries; live hardware providers remain platform-specific.");
        return FA_ACTION_OK;
    }

    if (strcmp(id, "processor-benchmark") == 0) {
        pl_suite_result result;
        if (pl_processor_benchmark_suite(UINT64_C(1000000), 1u, 1u, &result) != 0) {
            (void)snprintf(output, output_capacity, "Bounded processor benchmark failed.");
            return FA_ACTION_FAILED;
        }
        (void)snprintf(output, output_capacity,
            "Integer: %.2f ms\nMemory: %.2f ms\nMatrix: %.2f ms\n"
            "Checksum: %" PRIu64 "\nIntegrity: %s\n"
            "Local comparative measurement; not a processor certification.",
            result.integer_ms, result.memory_ms, result.matrix_ms,
            result.checksum, result.integrity_ok ? "PASS" : "CHECK");
        return FA_ACTION_OK;
    }

    return FA_ACTION_NOT_AVAILABLE;
}
