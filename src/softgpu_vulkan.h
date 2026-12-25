#ifndef PYTYLIKI_SOFTGPU_VULKAN_H
#define PYTYLIKI_SOFTGPU_VULKAN_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_VK_ABI_VERSION 1u
#define PL_SG_VK_MAX_HEAPS 16u

typedef struct pl_sg_vk_device pl_sg_vk_device;
typedef uint64_t pl_sg_vk_buffer;

enum {
    PL_SG_VK_BUFFER_STORAGE = 1u << 0,
    PL_SG_VK_BUFFER_VERTEX = 1u << 1,
    PL_SG_VK_BUFFER_INDEX = 1u << 2,
    PL_SG_VK_BUFFER_UNIFORM = 1u << 3,
    PL_SG_VK_BUFFER_TRANSFER_SOURCE = 1u << 4,
    PL_SG_VK_BUFFER_TRANSFER_DESTINATION = 1u << 5
};

typedef struct {
    uint64_t size_bytes;
    uint32_t device_local;
    uint32_t multi_instance;
} pl_sg_vk_heap_info;

typedef struct {
    char device_name[256];
    uint32_t api_version;
    uint32_t driver_version;
    uint32_t vendor_id;
    uint32_t device_id;
    uint32_t device_type;
    uint32_t hardware_accelerated;
    uint32_t graphics_queue;
    uint32_t compute_queue;
    uint32_t heap_count;
    uint64_t device_local_heap_bytes;
    pl_sg_vk_heap_info heaps[PL_SG_VK_MAX_HEAPS];
} pl_sg_vk_device_info;

/* Compiled only when a Vulkan SDK/loader is found by CMake. */
pl_sg_status pl_sg_vk_device_open(uint32_t physical_device_index,
                                 pl_sg_vk_device **device,
                                 pl_sg_vk_device_info *info);
void pl_sg_vk_device_close(pl_sg_vk_device *device);
pl_sg_status pl_sg_vk_buffer_create(pl_sg_vk_device *device,
                                    uint64_t size_bytes,
                                    uint32_t usage,
                                    pl_sg_vk_buffer *buffer);
pl_sg_status pl_sg_vk_buffer_destroy(pl_sg_vk_device *device,
                                     pl_sg_vk_buffer buffer);
pl_sg_status pl_sg_vk_buffer_upload(pl_sg_vk_device *device,
                                    pl_sg_vk_buffer buffer,
                                    const void *source, size_t bytes);
pl_sg_status pl_sg_vk_buffer_download(pl_sg_vk_device *device,
                                      pl_sg_vk_buffer buffer,
                                      void *destination, size_t bytes);
uint64_t pl_sg_vk_device_local_bytes(const pl_sg_vk_device *device);

#ifdef __cplusplus
}
#endif
#endif
