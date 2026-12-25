#ifndef PYTYLIKI_SOFTGPU_CUDA_DRIVER_H
#define PYTYLIKI_SOFTGPU_CUDA_DRIVER_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_CUDA_DRIVER_ABI_VERSION 1u
#define PL_SG_CUDA_DRIVER_NAME_CAPACITY 256u

typedef struct pl_sg_cuda_driver pl_sg_cuda_driver;
typedef uint64_t pl_sg_cuda_device_pointer;

typedef struct {
    char name[PL_SG_CUDA_DRIVER_NAME_CAPACITY];
    uint32_t compute_major;
    uint32_t compute_minor;
    uint32_t multiprocessor_count;
    uint32_t warp_size;
    uint64_t total_device_memory_bytes;
    uint32_t driver_version;
    uint32_t context_api_version;
} pl_sg_cuda_device_info;

/* This adapter uses the installed NVIDIA CUDA Driver API. It requires a
 * compatible NVIDIA driver and CUDA Toolkit headers/library at build time. */
pl_sg_status pl_sg_cuda_driver_open(uint32_t device_index,
                                   pl_sg_cuda_driver **driver,
                                   pl_sg_cuda_device_info *info);
void pl_sg_cuda_driver_close(pl_sg_cuda_driver *driver);
pl_sg_status pl_sg_cuda_driver_alloc(pl_sg_cuda_driver *driver,
                                     size_t bytes,
                                     pl_sg_cuda_device_pointer *pointer);
pl_sg_status pl_sg_cuda_driver_free(pl_sg_cuda_driver *driver,
                                    pl_sg_cuda_device_pointer pointer);
pl_sg_status pl_sg_cuda_driver_copy_to_device(
    pl_sg_cuda_driver *driver, pl_sg_cuda_device_pointer destination,
    const void *source, size_t bytes);
pl_sg_status pl_sg_cuda_driver_copy_from_device(
    pl_sg_cuda_driver *driver, void *destination,
    pl_sg_cuda_device_pointer source, size_t bytes);
pl_sg_status pl_sg_cuda_driver_load_ptx(pl_sg_cuda_driver *driver,
                                        const char *ptx_path);
pl_sg_status pl_sg_cuda_driver_launch(
    pl_sg_cuda_driver *driver, const char *kernel_name,
    uint32_t grid_x, uint32_t grid_y, uint32_t grid_z,
    uint32_t block_x, uint32_t block_y, uint32_t block_z,
    uint32_t shared_memory_bytes, void **kernel_parameters);

#ifdef __cplusplus
}
#endif
#endif
