#include "softgpu_d3d12.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    pl_sg_d3d12_device *device = NULL;
    pl_sg_d3d12_device_info info;
    pl_sg_d3d12_buffer *buffer = NULL;
    uint32_t input[64];
    uint32_t output[64];
    size_t i;
    const pl_sg_status opened = pl_sg_d3d12_device_open(0, 1, &device, &info);
    if (opened == PL_SG_ERR_UNSUPPORTED) {
        puts("Direct3D 12 provider unavailable; skipped.");
        return 77;
    }
    assert(opened == PL_SG_OK && device != NULL);
    assert(info.adapter_name[0] != '\0');
    assert(pl_sg_d3d12_buffer_create(device, sizeof(input), &buffer) == PL_SG_OK);
    for (i = 0u; i < 64u; ++i) input[i] = (uint32_t)(i * 13u);
    assert(pl_sg_d3d12_buffer_upload(device, buffer, input, sizeof(input)) == PL_SG_OK);
    (void)memset(output, 0, sizeof(output));
    assert(pl_sg_d3d12_buffer_download(device, buffer, output, sizeof(output)) == PL_SG_OK);
    assert(memcmp(input, output, sizeof(input)) == 0);
    pl_sg_d3d12_buffer_destroy(buffer);
    pl_sg_d3d12_device_close(device);
    puts("Pytyliki Direct3D 12 device/resource tests passed.");
    return 0;
}
