#include "softgpu.h"
#include "softgpu_cpu.h"

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#if defined(PYTYLIKI_HAVE_VULKAN)
#include "softgpu_vulkan.h"
#endif
#if defined(PYTYLIKI_HAVE_CUDA_DRIVER)
#include "softgpu_cuda_driver.h"
#endif
#if defined(PYTYLIKI_HAVE_D3D12)
#include "softgpu_d3d12.h"
#endif

static void json_string(const char *value) {
    const unsigned char *p = (const unsigned char *)(value != NULL ? value : "");
    putchar('"');
    while (*p != 0u) {
        if (*p == '"' || *p == '\\') {
            putchar('\\');
            putchar((int)*p);
        } else if (*p < 0x20u) {
            (void)printf("\\u%04x", (unsigned int)*p);
        } else {
            putchar((int)*p);
        }
        ++p;
    }
    putchar('"');
}

static const char *status_reason(pl_sg_status status) {
    switch (status) {
        case PL_SG_OK: return "ok";
        case PL_SG_ERR_UNSUPPORTED: return "no_compatible_provider_or_device";
        case PL_SG_ERR_DEVICE: return "device_or_driver_error";
        case PL_SG_ERR_BUDGET: return "memory_budget_or_allocation_error";
        default: return "provider_initialization_failed";
    }
}

static const char *vulkan_device_kind(uint32_t type) {
    switch (type) {
        case 1u: return "integrated_gpu";
        case 2u: return "discrete_gpu";
        case 3u: return "virtual_gpu";
        case 4u: return "cpu_software";
        default: return "other";
    }
}

int main(void) {
    pl_sg_context cpu_context;
    pl_sg_device_info cpu_device;
    pl_sg_cpu_info cpu;
    uint32_t native_provider_count = 0u;
    uint32_t hardware_provider_count = 0u;
    uint32_t software_provider_count = 1u;
    uint32_t vulkan_compiled = 0u;
    uint32_t vulkan_available = 0u;
    uint32_t vulkan_hardware = 0u;
    uint32_t vulkan_type = 0u;
    uint64_t vulkan_local_memory = 0u;
    char vulkan_name[256] = "";
    uint32_t cuda_compiled = 0u;
    uint32_t cuda_available = 0u;
    uint64_t cuda_memory = 0u;
    char cuda_name[256] = "";
    uint32_t d3d12_compiled = 0u;
    uint32_t d3d12_available = 0u;
    uint32_t d3d12_hardware = 0u;
    uint32_t d3d12_warp = 0u;
    uint64_t d3d12_local_budget = 0u;
    uint64_t d3d12_local_usage = 0u;
    char d3d12_name[256] = "";

    if (pl_sg_init(&cpu_context, PL_SG_DEFAULT_BUDGET_BYTES) != PL_SG_OK ||
        pl_sg_query_device(&cpu_context, &cpu_device) != PL_SG_OK ||
        pl_sg_cpu_query(&cpu) != PL_SG_OK) {
        (void)fprintf(stderr, "pytyliki-gpu-probe: CPU software backend failed\n");
        return 2;
    }

#if defined(PYTYLIKI_HAVE_VULKAN)
    {
        pl_sg_vk_device *device = NULL;
        pl_sg_vk_device_info info;
        const pl_sg_status result = pl_sg_vk_device_open(0u, &device, &info);
        vulkan_compiled = 1u;
        if (result == PL_SG_OK) {
            vulkan_available = 1u;
            vulkan_hardware = info.hardware_accelerated;
            vulkan_type = info.device_type;
            vulkan_local_memory = info.device_local_heap_bytes;
            (void)snprintf(vulkan_name, sizeof(vulkan_name), "%s", info.device_name);
            native_provider_count += 1u;
            if (vulkan_hardware != 0u) {
                hardware_provider_count += 1u;
            } else {
                software_provider_count += 1u;
            }
            pl_sg_vk_device_close(device);
        }
    }
#endif

#if defined(PYTYLIKI_HAVE_CUDA_DRIVER)
    {
        pl_sg_cuda_driver *driver = NULL;
        pl_sg_cuda_device_info info;
        const pl_sg_status result = pl_sg_cuda_driver_open(0u, &driver, &info);
        cuda_compiled = 1u;
        if (result == PL_SG_OK) {
            cuda_available = 1u;
            cuda_memory = info.total_device_memory_bytes;
            (void)snprintf(cuda_name, sizeof(cuda_name), "%s", info.name);
            native_provider_count += 1u;
            hardware_provider_count += 1u;
            pl_sg_cuda_driver_close(driver);
        }
    }
#endif

#if defined(PYTYLIKI_HAVE_D3D12)
    {
        pl_sg_d3d12_device *device = NULL;
        pl_sg_d3d12_device_info info;
        const pl_sg_status result = pl_sg_d3d12_device_open(0, 1, &device, &info);
        d3d12_compiled = 1u;
        if (result == PL_SG_OK) {
            d3d12_available = 1u;
            d3d12_hardware = info.hardware_accelerated;
            d3d12_warp = info.warp_software_adapter;
            d3d12_local_budget = info.local_memory_budget_bytes;
            d3d12_local_usage = info.local_memory_usage_bytes;
            (void)snprintf(d3d12_name, sizeof(d3d12_name), "%s", info.adapter_name);
            native_provider_count += 1u;
            if (d3d12_hardware != 0u) {
                hardware_provider_count += 1u;
            } else {
                software_provider_count += 1u;
            }
            pl_sg_d3d12_device_close(device);
        }
    }
#endif

    (void)printf("{\n");
    (void)printf("  \"schema\": \"pytyliki.gpu-backend-inventory.v1\",\n");
    (void)printf("  \"provider\": \"pytyliki-gpu-probe\",\n");
    (void)printf("  \"cpu_backend\": \"cpu-simd-parallel\",\n");
    (void)printf("  \"cpu_simd_feature_bits\": %u,\n", cpu.feature_bits);
    (void)printf("  \"logical_processors\": %u,\n", cpu.logical_processors);
    (void)printf("  \"recommended_workers\": %u,\n", cpu.recommended_workers);
    (void)printf("  \"cpu_memory_budget_bytes\": %llu,\n",
                 (unsigned long long)cpu_device.memory_budget_bytes);
    (void)printf("  \"vulkan_compiled\": %s,\n", vulkan_compiled ? "true" : "false");
    (void)printf("  \"vulkan_available\": %s,\n", vulkan_available ? "true" : "false");
    (void)printf("  \"vulkan_hardware_accelerated\": %s,\n", vulkan_hardware ? "true" : "false");
    (void)printf("  \"vulkan_device_type\": ");
    json_string(vulkan_available ? vulkan_device_kind(vulkan_type) : "unavailable");
    (void)printf(",\n  \"vulkan_device_name\": ");
    json_string(vulkan_name);
    (void)printf(",\n  \"vulkan_device_local_heap_bytes\": %llu,\n",
                 (unsigned long long)vulkan_local_memory);
    (void)printf("  \"cuda_driver_compiled\": %s,\n", cuda_compiled ? "true" : "false");
    (void)printf("  \"cuda_driver_available\": %s,\n", cuda_available ? "true" : "false");
    (void)printf("  \"cuda_driver_device_name\": ");
    json_string(cuda_name);
    (void)printf(",\n  \"cuda_driver_device_memory_bytes\": %llu,\n",
                 (unsigned long long)cuda_memory);
    (void)printf("  \"d3d12_compiled\": %s,\n", d3d12_compiled ? "true" : "false");
    (void)printf("  \"d3d12_available\": %s,\n", d3d12_available ? "true" : "false");
    (void)printf("  \"d3d12_hardware_accelerated\": %s,\n", d3d12_hardware ? "true" : "false");
    (void)printf("  \"d3d12_warp_software_adapter\": %s,\n", d3d12_warp ? "true" : "false");
    (void)printf("  \"d3d12_adapter_name\": ");
    json_string(d3d12_name);
    (void)printf(",\n  \"d3d12_local_memory_budget_bytes\": %llu,\n",
                 (unsigned long long)d3d12_local_budget);
    (void)printf("  \"d3d12_local_memory_usage_bytes\": %llu,\n",
                 (unsigned long long)d3d12_local_usage);
    (void)printf("  \"native_provider_count\": %u,\n", native_provider_count);
    (void)printf("  \"hardware_provider_count\": %u,\n", hardware_provider_count);
    (void)printf("  \"software_provider_count\": %u,\n", software_provider_count);
    (void)printf("  \"controls_performed\": false\n");
    (void)printf("}\n");
    return 0;
}
