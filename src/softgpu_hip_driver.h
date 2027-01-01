#ifndef PYTYLIKI_SOFTGPU_HIP_DRIVER_H
#define PYTYLIKI_SOFTGPU_HIP_DRIVER_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_HIP_DRIVER_ABI_VERSION 1u
#define PL_SG_HIP_DRIVER_NAME_CAPACITY 256u
#define PL_SG_HIP_DRIVER_ARCH_CAPACITY 64u

typedef struct pl_sg_hip_driver pl_sg_hip_driver;
typedef uint64_t pl_sg_hip_device_pointer;

typedef struct {
    char name[PL_SG_HIP_DRIVER_NAME_CAPACITY];
    char architecture[PL_SG_HIP_DRIVER_ARCH_CAPACITY];
    uint32_t multiprocessor_count;
    uint32_t wavefront_size;
    uint64_t total_device_memory_bytes;
    uint32_t driver_version;
    uint32_t runtime_version;
} pl_sg_hip_device_info;

/* AMD kernels are architecture-specific HIP-Clang code objects, normally .hsaco. */
pl_sg_status pl_sg_hip_driver_open(uint32_t device_index,
                                  pl_sg_hip_driver **driver,
                                  pl_sg_hip_device_info *info);
void pl_sg_hip_driver_close(pl_sg_hip_driver *driver);
pl_sg_status pl_sg_hip_driver_alloc(pl_sg_hip_driver *driver,
                                    size_t bytes,
                                    pl_sg_hip_device_pointer *pointer);
pl_sg_status pl_sg_hip_driver_free(pl_sg_hip_driver *driver,
                                   pl_sg_hip_device_pointer pointer);
pl_sg_status pl_sg_hip_driver_copy_to_device(
    pl_sg_hip_driver *driver, pl_sg_hip_device_pointer destination,
    const void *source, size_t bytes);
pl_sg_status pl_sg_hip_driver_copy_from_device(
    pl_sg_hip_driver *driver, void *destination,
    pl_sg_hip_device_pointer source, size_t bytes);
pl_sg_status pl_sg_hip_driver_load_code_object(pl_sg_hip_driver *driver,
                                               const char *code_object_path);
pl_sg_status pl_sg_hip_driver_launch(
    pl_sg_hip_driver *driver, const char *kernel_name,
    uint32_t grid_x, uint32_t grid_y, uint32_t grid_z,
    uint32_t block_x, uint32_t block_y, uint32_t block_z,
    uint32_t shared_memory_bytes, void **kernel_parameters);

#ifdef __cplusplus
}
#endif
#endif
