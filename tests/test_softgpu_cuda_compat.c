#include "softgpu_cuda_compat.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint32_t *output;
} kernel_state;

static void add_thread_id(void *opaque, size_t global_id, size_t total_threads) {
    kernel_state *state = (kernel_state *)opaque;
    state->output[global_id] = (uint32_t)(global_id + total_threads);
}

int main(void) {
    pl_sg_cuda_compat_runtime *runtime = NULL;
    uint32_t host[256];
    uint32_t *device = NULL;
    kernel_state state;
    size_t i;
    for (i = 0u; i < 256u; ++i) host[i] = 0u;

    assert(pl_sg_cuda_compat_create(4096u, 16u, &runtime) == PL_SG_OK);
    assert(pl_sg_cuda_compat_malloc(runtime, sizeof(host),
                                    (void **)&device) == PL_SG_OK);
    assert(pl_sg_cuda_compat_allocated_bytes(runtime) == sizeof(host));
    assert(pl_sg_cuda_compat_memcpy(runtime, device, host, sizeof(host),
                                    PL_SG_CUDA_COPY_HOST_TO_DEVICE) == PL_SG_OK);
    state.output = device;
    assert(pl_sg_cuda_compat_launch_1d(runtime, 16u, 16u, 4u,
                                       add_thread_id, &state) == PL_SG_OK);
    assert(device[0] == 256u && device[255] == 511u);
    assert(pl_sg_cuda_compat_synchronize(runtime) == PL_SG_OK);
    (void)memset(host, 0, sizeof(host));
    assert(pl_sg_cuda_compat_memcpy(runtime, host, device, sizeof(host),
                                    PL_SG_CUDA_COPY_DEVICE_TO_HOST) == PL_SG_OK);
    assert(host[100] == 356u);
    assert(pl_sg_cuda_compat_memcpy(runtime, host, device, sizeof(host),
                                    (pl_sg_cuda_copy_kind)99) == PL_SG_ERR_ARGUMENT);
    assert(pl_sg_cuda_compat_free(runtime, device) == PL_SG_OK);
    assert(pl_sg_cuda_compat_allocated_bytes(runtime) == 0u);
    pl_sg_cuda_compat_destroy(runtime);
    puts("Pytyliki CUDA compatibility runtime tests passed.");
    return 0;
}
