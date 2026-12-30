#include "softgpu_cuda_driver.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    pl_sg_cuda_driver *driver = NULL;
    pl_sg_cuda_device_info info;
    pl_sg_cuda_device_pointer pointer = 0u;
    uint32_t input[64];
    uint32_t output[64];
    size_t i;
    const pl_sg_status opened = pl_sg_cuda_driver_open(0u, &driver, &info);
    if (opened == PL_SG_ERR_UNSUPPORTED) {
        puts("CUDA Driver API unavailable; skipped.");
        return 77;
    }
    assert(opened == PL_SG_OK && driver != NULL);
    assert(info.name[0] != '\0');
    assert(info.total_device_memory_bytes > 0u);
    assert(pl_sg_cuda_driver_alloc(driver, sizeof(input), &pointer) == PL_SG_OK);
    for (i = 0u; i < 64u; ++i) input[i] = (uint32_t)(i * 11u);
    assert(pl_sg_cuda_driver_copy_to_device(driver, pointer, input,
                                             sizeof(input)) == PL_SG_OK);
    (void)memset(output, 0, sizeof(output));
    assert(pl_sg_cuda_driver_copy_from_device(driver, output, pointer,
                                               sizeof(output)) == PL_SG_OK);
    assert(memcmp(input, output, sizeof(input)) == 0);
    assert(pl_sg_cuda_driver_free(driver, pointer) == PL_SG_OK);
    pl_sg_cuda_driver_close(driver);
    puts("Pytyliki NVIDIA CUDA Driver API tests passed.");
    return 0;
}
