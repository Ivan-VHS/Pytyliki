#ifndef PYTYLIKI_SOFTGPU_CUDA_COMPAT_H
#define PYTYLIKI_SOFTGPU_CUDA_COMPAT_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_CUDA_COMPAT_ABI_VERSION 1u
#define PL_SG_CUDA_COMPAT_MAX_ALLOCATIONS 4096u

typedef struct pl_sg_cuda_compat_runtime pl_sg_cuda_compat_runtime;

typedef enum {
    PL_SG_CUDA_COPY_HOST_TO_DEVICE = 1,
    PL_SG_CUDA_COPY_DEVICE_TO_HOST = 2,
    PL_SG_CUDA_COPY_DEVICE_TO_DEVICE = 3
} pl_sg_cuda_copy_kind;

/* A trusted host callback is invoked once per logical CUDA-style thread.
 * This is a bounded compatibility subset, not NVIDIA CUDA ABI/PTX support. */
typedef void (*pl_sg_cuda_host_kernel_fn)(void *user_data,
                                          size_t global_thread_id,
                                          size_t total_threads);

pl_sg_status pl_sg_cuda_compat_create(uint64_t memory_budget_bytes,
                                      uint32_t allocation_limit,
                                      pl_sg_cuda_compat_runtime **runtime);
void pl_sg_cuda_compat_destroy(pl_sg_cuda_compat_runtime *runtime);
pl_sg_status pl_sg_cuda_compat_malloc(pl_sg_cuda_compat_runtime *runtime,
                                      size_t bytes, void **device_pointer);
pl_sg_status pl_sg_cuda_compat_free(pl_sg_cuda_compat_runtime *runtime,
                                    void *device_pointer);
pl_sg_status pl_sg_cuda_compat_memcpy(pl_sg_cuda_compat_runtime *runtime,
                                      void *destination,
                                      const void *source,
                                      size_t bytes,
                                      pl_sg_cuda_copy_kind kind);
pl_sg_status pl_sg_cuda_compat_launch_1d(pl_sg_cuda_compat_runtime *runtime,
                                         size_t grid_size,
                                         size_t block_size,
                                         uint32_t worker_limit,
                                         pl_sg_cuda_host_kernel_fn kernel,
                                         void *user_data);
pl_sg_status pl_sg_cuda_compat_synchronize(pl_sg_cuda_compat_runtime *runtime);
uint64_t pl_sg_cuda_compat_allocated_bytes(
    const pl_sg_cuda_compat_runtime *runtime);

#ifdef __cplusplus
}
#endif
#endif
