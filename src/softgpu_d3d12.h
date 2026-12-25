#ifndef PYTYLIKI_SOFTGPU_D3D12_H
#define PYTYLIKI_SOFTGPU_D3D12_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_D3D12_ABI_VERSION 1u
#define PL_SG_D3D12_NAME_CAPACITY 256u

typedef struct pl_sg_d3d12_device pl_sg_d3d12_device;
typedef struct pl_sg_d3d12_buffer pl_sg_d3d12_buffer;

typedef struct {
    char adapter_name[PL_SG_D3D12_NAME_CAPACITY];
    uint32_t hardware_accelerated;
    uint32_t warp_software_adapter;
    uint32_t feature_level;
    uint64_t dedicated_video_memory_bytes;
    uint64_t shared_system_memory_bytes;
    uint64_t local_memory_budget_bytes;
    uint64_t local_memory_usage_bytes;
} pl_sg_d3d12_device_info;

/* Windows-only Direct3D 12 provider. WARP is an official software adapter;
 * the hardware path uses the installed vendor driver through DXGI/D3D12. */
pl_sg_status pl_sg_d3d12_device_open(int prefer_warp,
                                     int allow_warp_fallback,
                                     pl_sg_d3d12_device **device,
                                     pl_sg_d3d12_device_info *info);
void pl_sg_d3d12_device_close(pl_sg_d3d12_device *device);
pl_sg_status pl_sg_d3d12_buffer_create(pl_sg_d3d12_device *device,
                                       uint64_t size_bytes,
                                       pl_sg_d3d12_buffer **buffer);
void pl_sg_d3d12_buffer_destroy(pl_sg_d3d12_buffer *buffer);
pl_sg_status pl_sg_d3d12_buffer_upload(pl_sg_d3d12_device *device,
                                       pl_sg_d3d12_buffer *buffer,
                                       const void *source, size_t bytes);
pl_sg_status pl_sg_d3d12_buffer_download(pl_sg_d3d12_device *device,
                                         pl_sg_d3d12_buffer *buffer,
                                         void *destination, size_t bytes);
pl_sg_status pl_sg_d3d12_refresh_memory_info(pl_sg_d3d12_device *device,
                                             pl_sg_d3d12_device_info *info);

#ifdef __cplusplus
}
#endif
#endif
