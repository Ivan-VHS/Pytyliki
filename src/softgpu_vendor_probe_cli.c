#include <stdio.h>
#include <stdint.h>

#if defined(PYTYLIKI_HAVE_CUDA_DRIVER)
#include "softgpu_cuda_driver.h"
#endif
#if defined(PYTYLIKI_HAVE_HIP_DRIVER)
#include "softgpu_hip_driver.h"
#endif

static void print_json_string(const char *value) {
    const unsigned char *cursor = (const unsigned char *)(value != NULL ? value : "");
    (void)putchar('"');
    while (*cursor != 0u) {
        const unsigned char character = *cursor++;
        switch (character) {
            case '"': (void)fputs("\\\"", stdout); break;
            case '\\': (void)fputs("\\\\", stdout); break;
            case '\b': (void)fputs("\\b", stdout); break;
            case '\f': (void)fputs("\\f", stdout); break;
            case '\n': (void)fputs("\\n", stdout); break;
            case '\r': (void)fputs("\\r", stdout); break;
            case '\t': (void)fputs("\\t", stdout); break;
            default:
                if (character < 0x20u) {
                    (void)printf("\\u%04x", (unsigned int)character);
                } else {
                    (void)putchar((int)character);
                }
                break;
        }
    }
    (void)putchar('"');
}

int main(void) {
    uint32_t cuda_compiled = 0u, cuda_available = 0u;
    uint32_t hip_compiled = 0u, hip_available = 0u;
    uint64_t cuda_memory = 0u, hip_memory = 0u;
    char cuda_name[256] = "";
    char hip_name[256] = "";
    char hip_arch[64] = "";

#if defined(PYTYLIKI_HAVE_CUDA_DRIVER)
    {
        pl_sg_cuda_driver *driver = NULL;
        pl_sg_cuda_device_info info;
        cuda_compiled = 1u;
        if (pl_sg_cuda_driver_open(0u, &driver, &info) == PL_SG_OK) {
            cuda_available = 1u;
            cuda_memory = info.total_device_memory_bytes;
            (void)snprintf(cuda_name, sizeof(cuda_name), "%s", info.name);
            pl_sg_cuda_driver_close(driver);
        }
    }
#endif
#if defined(PYTYLIKI_HAVE_HIP_DRIVER)
    {
        pl_sg_hip_driver *driver = NULL;
        pl_sg_hip_device_info info;
        hip_compiled = 1u;
        if (pl_sg_hip_driver_open(0u, &driver, &info) == PL_SG_OK) {
            hip_available = 1u;
            hip_memory = info.total_device_memory_bytes;
            (void)snprintf(hip_name, sizeof(hip_name), "%s", info.name);
            (void)snprintf(hip_arch, sizeof(hip_arch), "%s", info.architecture);
            pl_sg_hip_driver_close(driver);
        }
    }
#endif

    (void)printf("{\n");
    (void)printf("  \"schema\": \"pytyliki.vendor-gpu-inventory.v1\",\n");
    (void)printf("  \"nvidia_cuda_compiled\": %s,\n", cuda_compiled ? "true" : "false");
    (void)printf("  \"nvidia_cuda_available\": %s,\n", cuda_available ? "true" : "false");
    (void)printf("  \"nvidia_cuda_device_name\": ");
    print_json_string(cuda_name);
    (void)puts(",");
    (void)printf("  \"nvidia_cuda_memory_bytes\": %llu,\n", (unsigned long long)cuda_memory);
    (void)printf("  \"amd_hip_compiled\": %s,\n", hip_compiled ? "true" : "false");
    (void)printf("  \"amd_hip_available\": %s,\n", hip_available ? "true" : "false");
    (void)printf("  \"amd_hip_device_name\": ");
    print_json_string(hip_name);
    (void)puts(",");
    (void)printf("  \"amd_hip_architecture\": ");
    print_json_string(hip_arch);
    (void)puts(",");
    (void)printf("  \"amd_hip_memory_bytes\": %llu,\n", (unsigned long long)hip_memory);
    (void)printf("  \"controls_performed\": false\n");
    (void)printf("}\n");
    return 0;
}
