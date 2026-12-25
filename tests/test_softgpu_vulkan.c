#include "softgpu_vulkan.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    pl_sg_vk_device *device = NULL;
    pl_sg_vk_device_info info;
    pl_sg_vk_buffer buffer = 0u;
    uint32_t input[64];
    uint32_t output[64];
    size_t i;
    const pl_sg_status opened = pl_sg_vk_device_open(0u, &device, &info);
    if (opened == PL_SG_ERR_UNSUPPORTED) {
        puts("Vulkan provider unavailable; skipped.");
        return 77;
    }
    assert(opened == PL_SG_OK && device != NULL);
    assert(info.device_name[0] != '\0');
    assert(pl_sg_vk_buffer_create(device, sizeof(input),
        PL_SG_VK_BUFFER_STORAGE |
        PL_SG_VK_BUFFER_TRANSFER_SOURCE |
        PL_SG_VK_BUFFER_TRANSFER_DESTINATION, &buffer) == PL_SG_OK);
    for (i = 0u; i < 64u; ++i) input[i] = (uint32_t)(i * 7u);
    assert(pl_sg_vk_buffer_upload(device, buffer, input, sizeof(input)) == PL_SG_OK);
    (void)memset(output, 0, sizeof(output));
    assert(pl_sg_vk_buffer_download(device, buffer, output, sizeof(output)) == PL_SG_OK);
    assert(memcmp(input, output, sizeof(input)) == 0);
    assert(pl_sg_vk_buffer_destroy(device, buffer) == PL_SG_OK);
    pl_sg_vk_device_close(device);
    puts("Pytyliki Vulkan resource transfer tests passed.");
    return 0;
}
