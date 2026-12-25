#include "softgpu_vulkan.h"

#include <vulkan/vulkan.h>
#include <stdlib.h>
#include <string.h>

#define PL_SG_VK_BUFFER_SLOTS 256u

typedef struct {
    VkBuffer buffer;
    VkDeviceMemory memory;
    VkDeviceSize size;
    uint32_t memory_type;
    uint32_t memory_flags;
    uint32_t generation;
    uint32_t active;
} pl_sg_vk_buffer_slot;

struct pl_sg_vk_device {
    VkInstance instance;
    VkPhysicalDevice physical;
    VkDevice logical;
    VkQueue queue;
    uint32_t queue_family;
    VkPhysicalDeviceMemoryProperties memory_properties;
    uint64_t device_local_bytes;
    uint64_t allocated_bytes;
    pl_sg_vk_buffer_slot *buffers;
};

typedef struct {
    VkBuffer buffer;
    VkDeviceMemory memory;
    VkDeviceSize size;
    uint32_t memory_type;
    uint32_t memory_flags;
} pl_sg_vk_raw_buffer;

static uint64_t pl_sg_vk_make_handle(uint32_t slot, uint32_t generation) {
    return ((uint64_t)generation << 32u) | (uint64_t)(slot + 1u);
}

static int pl_sg_vk_decode_handle(pl_sg_vk_buffer handle,
                                  uint32_t *slot, uint32_t *generation) {
    uint32_t encoded_slot = (uint32_t)(handle & UINT64_C(0xffffffff));
    if (encoded_slot == 0u || slot == NULL || generation == NULL) {
        return 0;
    }
    *slot = encoded_slot - 1u;
    *generation = (uint32_t)(handle >> 32u);
    return *generation != 0u;
}

static pl_sg_vk_buffer_slot *pl_sg_vk_get_buffer(pl_sg_vk_device *device,
                                                 pl_sg_vk_buffer handle) {
    uint32_t slot;
    uint32_t generation;
    if (device == NULL || !pl_sg_vk_decode_handle(handle, &slot, &generation) ||
        slot >= PL_SG_VK_BUFFER_SLOTS) {
        return NULL;
    }
    if (device->buffers[slot].active == 0u ||
        device->buffers[slot].generation != generation) {
        return NULL;
    }
    return &device->buffers[slot];
}

static int pl_sg_vk_find_memory_type(pl_sg_vk_device *device,
                                     uint32_t type_bits,
                                     VkMemoryPropertyFlags required,
                                     VkMemoryPropertyFlags preferred,
                                     uint32_t *index,
                                     uint32_t *selected_flags) {
    uint32_t i;
    int fallback = -1;
    for (i = 0u; i < device->memory_properties.memoryTypeCount; ++i) {
        VkMemoryPropertyFlags flags;
        if ((type_bits & (1u << i)) == 0u) {
            continue;
        }
        flags = device->memory_properties.memoryTypes[i].propertyFlags;
        if ((flags & required) != required) {
            continue;
        }
        if ((flags & preferred) == preferred) {
            *index = i;
            *selected_flags = (uint32_t)flags;
            return 1;
        }
        if (fallback < 0) {
            fallback = (int)i;
        }
    }
    if (fallback < 0) {
        return 0;
    }
    *index = (uint32_t)fallback;
    *selected_flags = (uint32_t)device->memory_properties.memoryTypes[*index].propertyFlags;
    return 1;
}

static pl_sg_status pl_sg_vk_raw_buffer_create(pl_sg_vk_device *device,
                                              VkDeviceSize size,
                                              VkBufferUsageFlags usage,
                                              VkMemoryPropertyFlags required,
                                              VkMemoryPropertyFlags preferred,
                                              pl_sg_vk_raw_buffer *raw) {
    VkBufferCreateInfo buffer_info;
    VkMemoryRequirements requirements;
    VkMemoryAllocateInfo allocation_info;
    VkResult result;
    uint32_t type_index;
    uint32_t memory_flags;
    if (device == NULL || raw == NULL || size == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(raw, 0, sizeof(*raw));
    (void)memset(&buffer_info, 0, sizeof(buffer_info));
    buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size = size;
    buffer_info.usage = usage;
    buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    result = vkCreateBuffer(device->logical, &buffer_info, NULL, &raw->buffer);
    if (result != VK_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    vkGetBufferMemoryRequirements(device->logical, raw->buffer, &requirements);
    if (!pl_sg_vk_find_memory_type(device, requirements.memoryTypeBits,
                                   required, preferred, &type_index,
                                   &memory_flags)) {
        vkDestroyBuffer(device->logical, raw->buffer, NULL);
        raw->buffer = VK_NULL_HANDLE;
        return PL_SG_ERR_UNSUPPORTED;
    }
    (void)memset(&allocation_info, 0, sizeof(allocation_info));
    allocation_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation_info.allocationSize = requirements.size;
    allocation_info.memoryTypeIndex = type_index;
    result = vkAllocateMemory(device->logical, &allocation_info, NULL, &raw->memory);
    if (result != VK_SUCCESS) {
        vkDestroyBuffer(device->logical, raw->buffer, NULL);
        raw->buffer = VK_NULL_HANDLE;
        return PL_SG_ERR_BUDGET;
    }
    result = vkBindBufferMemory(device->logical, raw->buffer, raw->memory, 0u);
    if (result != VK_SUCCESS) {
        vkFreeMemory(device->logical, raw->memory, NULL);
        vkDestroyBuffer(device->logical, raw->buffer, NULL);
        (void)memset(raw, 0, sizeof(*raw));
        return PL_SG_ERR_DEVICE;
    }
    raw->size = requirements.size;
    raw->memory_type = type_index;
    raw->memory_flags = memory_flags;
    return PL_SG_OK;
}

static void pl_sg_vk_raw_buffer_destroy(pl_sg_vk_device *device,
                                        pl_sg_vk_raw_buffer *raw) {
    if (device == NULL || raw == NULL) {
        return;
    }
    if (raw->buffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(device->logical, raw->buffer, NULL);
    }
    if (raw->memory != VK_NULL_HANDLE) {
        vkFreeMemory(device->logical, raw->memory, NULL);
    }
    (void)memset(raw, 0, sizeof(*raw));
}

static pl_sg_status pl_sg_vk_copy_command(pl_sg_vk_device *device,
                                          VkBuffer source,
                                          VkBuffer destination,
                                          VkDeviceSize bytes) {
    VkCommandPool pool = VK_NULL_HANDLE;
    VkCommandBuffer command = VK_NULL_HANDLE;
    VkCommandPoolCreateInfo pool_info;
    VkCommandBufferAllocateInfo allocate_info;
    VkCommandBufferBeginInfo begin_info;
    VkBufferCopy region;
    VkSubmitInfo submit_info;
    VkResult result;
    pl_sg_status status = PL_SG_ERR_DEVICE;

    (void)memset(&pool_info, 0, sizeof(pool_info));
    pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    pool_info.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
    pool_info.queueFamilyIndex = device->queue_family;
    result = vkCreateCommandPool(device->logical, &pool_info, NULL, &pool);
    if (result != VK_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    (void)memset(&allocate_info, 0, sizeof(allocate_info));
    allocate_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandPool = pool;
    allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocate_info.commandBufferCount = 1u;
    result = vkAllocateCommandBuffers(device->logical, &allocate_info, &command);
    if (result != VK_SUCCESS) {
        vkDestroyCommandPool(device->logical, pool, NULL);
        return PL_SG_ERR_DEVICE;
    }
    (void)memset(&begin_info, 0, sizeof(begin_info));
    begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    result = vkBeginCommandBuffer(command, &begin_info);
    if (result != VK_SUCCESS) {
        goto cleanup;
    }
    region.srcOffset = 0u;
    region.dstOffset = 0u;
    region.size = bytes;
    vkCmdCopyBuffer(command, source, destination, 1u, &region);
    result = vkEndCommandBuffer(command);
    if (result != VK_SUCCESS) {
        goto cleanup;
    }
    (void)memset(&submit_info, 0, sizeof(submit_info));
    submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submit_info.commandBufferCount = 1u;
    submit_info.pCommandBuffers = &command;
    result = vkQueueSubmit(device->queue, 1u, &submit_info, VK_NULL_HANDLE);
    if (result != VK_SUCCESS) {
        goto cleanup;
    }
    result = vkQueueWaitIdle(device->queue);
    status = result == VK_SUCCESS ? PL_SG_OK : PL_SG_ERR_DEVICE;

cleanup:
    vkDestroyCommandPool(device->logical, pool, NULL);
    return status;
}

pl_sg_status pl_sg_vk_device_open(uint32_t physical_device_index,
                                 pl_sg_vk_device **device,
                                 pl_sg_vk_device_info *info) {
    VkApplicationInfo app_info;
    VkInstanceCreateInfo instance_info;
    VkPhysicalDevice *physical_devices = NULL;
    VkPhysicalDeviceProperties properties;
    VkPhysicalDeviceMemoryProperties memory_properties;
    VkQueueFamilyProperties *queue_families = NULL;
    uint32_t physical_count = 0u;
    uint32_t queue_count = 0u;
    uint32_t selected_queue = UINT32_MAX;
    uint32_t i;
    VkDeviceQueueCreateInfo queue_info;
    VkDeviceCreateInfo logical_info;
    VkDevice logical = VK_NULL_HANDLE;
    VkInstance instance = VK_NULL_HANDLE;
    float priority = 1.0f;
    pl_sg_vk_device *created = NULL;
    VkResult result;

    if (device == NULL || info == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    *device = NULL;
    (void)memset(info, 0, sizeof(*info));
    (void)memset(&app_info, 0, sizeof(app_info));
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pApplicationName = "Pytyliki Software GPU Host";
    app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.pEngineName = "Pytyliki";
    app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    app_info.apiVersion = VK_API_VERSION_1_0;
    (void)memset(&instance_info, 0, sizeof(instance_info));
    instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_info.pApplicationInfo = &app_info;
    result = vkCreateInstance(&instance_info, NULL, &instance);
    if (result != VK_SUCCESS) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    result = vkEnumeratePhysicalDevices(instance, &physical_count, NULL);
    if (result != VK_SUCCESS || physical_count == 0u ||
        physical_device_index >= physical_count) {
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_UNSUPPORTED;
    }
    physical_devices = (VkPhysicalDevice *)calloc(physical_count, sizeof(*physical_devices));
    if (physical_devices == NULL) {
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_BUDGET;
    }
    result = vkEnumeratePhysicalDevices(instance, &physical_count, physical_devices);
    if (result != VK_SUCCESS) {
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_DEVICE;
    }
    (void)memset(&properties, 0, sizeof(properties));
    vkGetPhysicalDeviceProperties(physical_devices[physical_device_index], &properties);
    vkGetPhysicalDeviceMemoryProperties(physical_devices[physical_device_index],
                                        &memory_properties);
    vkGetPhysicalDeviceQueueFamilyProperties(physical_devices[physical_device_index],
                                              &queue_count, NULL);
    queue_families = (VkQueueFamilyProperties *)calloc(queue_count, sizeof(*queue_families));
    if (queue_families == NULL) {
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_BUDGET;
    }
    vkGetPhysicalDeviceQueueFamilyProperties(physical_devices[physical_device_index],
                                              &queue_count, queue_families);
    for (i = 0u; i < queue_count; ++i) {
        VkQueueFlags flags = queue_families[i].queueFlags;
        if (queue_families[i].queueCount > 0u &&
            (flags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) != 0u) {
            if ((flags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) ==
                (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) {
                selected_queue = i;
                break;
            }
            if (selected_queue == UINT32_MAX) {
                selected_queue = i;
            }
        }
    }
    if (selected_queue == UINT32_MAX) {
        free(queue_families);
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_UNSUPPORTED;
    }

    (void)memset(&queue_info, 0, sizeof(queue_info));
    queue_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queue_info.queueFamilyIndex = selected_queue;
    queue_info.queueCount = 1u;
    queue_info.pQueuePriorities = &priority;
    (void)memset(&logical_info, 0, sizeof(logical_info));
    logical_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    logical_info.queueCreateInfoCount = 1u;
    logical_info.pQueueCreateInfos = &queue_info;
    result = vkCreateDevice(physical_devices[physical_device_index],
                            &logical_info, NULL, &logical);
    if (result != VK_SUCCESS) {
        free(queue_families);
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_DEVICE;
    }
    created = (pl_sg_vk_device *)calloc(1u, sizeof(*created));
    if (created == NULL) {
        vkDestroyDevice(logical, NULL);
        free(queue_families);
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_BUDGET;
    }
    created->buffers = (pl_sg_vk_buffer_slot *)calloc(
        PL_SG_VK_BUFFER_SLOTS, sizeof(*created->buffers));
    if (created->buffers == NULL) {
        free(created);
        vkDestroyDevice(logical, NULL);
        free(queue_families);
        free(physical_devices);
        vkDestroyInstance(instance, NULL);
        return PL_SG_ERR_BUDGET;
    }
    created->instance = instance;
    created->physical = physical_devices[physical_device_index];
    created->logical = logical;
    created->queue_family = selected_queue;
    created->memory_properties = memory_properties;
    vkGetDeviceQueue(logical, selected_queue, 0u, &created->queue);
    for (i = 0u; i < memory_properties.memoryHeapCount; ++i) {
        const VkMemoryHeap *heap = &memory_properties.memoryHeaps[i];
        const uint32_t is_local =
            (heap->flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0u;
        if (is_local != 0u) {
            created->device_local_bytes += (uint64_t)heap->size;
        }
        if (i < PL_SG_VK_MAX_HEAPS) {
            info->heaps[i].size_bytes = (uint64_t)heap->size;
            info->heaps[i].device_local = is_local;
#ifdef VK_MEMORY_HEAP_MULTI_INSTANCE_BIT
            info->heaps[i].multi_instance =
                (heap->flags & VK_MEMORY_HEAP_MULTI_INSTANCE_BIT) != 0u;
#endif
        }
    }
    info->heap_count = memory_properties.memoryHeapCount > PL_SG_VK_MAX_HEAPS
        ? PL_SG_VK_MAX_HEAPS : memory_properties.memoryHeapCount;
    info->device_local_heap_bytes = created->device_local_bytes;
    (void)strncpy(info->device_name, properties.deviceName,
                  sizeof(info->device_name) - 1u);
    info->api_version = properties.apiVersion;
    info->driver_version = properties.driverVersion;
    info->vendor_id = properties.vendorID;
    info->device_id = properties.deviceID;
    info->device_type = (uint32_t)properties.deviceType;
    info->hardware_accelerated =
        (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ||
         properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) ? 1u : 0u;
    info->graphics_queue =
        (queue_families[selected_queue].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0u;
    info->compute_queue =
        (queue_families[selected_queue].queueFlags & VK_QUEUE_COMPUTE_BIT) != 0u;
    free(queue_families);
    free(physical_devices);
    *device = created;
    return PL_SG_OK;
}

void pl_sg_vk_device_close(pl_sg_vk_device *device) {
    uint32_t i;
    if (device == NULL) {
        return;
    }
    if (device->logical != VK_NULL_HANDLE) {
        (void)vkDeviceWaitIdle(device->logical);
        for (i = 0u; i < PL_SG_VK_BUFFER_SLOTS; ++i) {
            pl_sg_vk_buffer_slot *slot = &device->buffers[i];
            if (slot->active != 0u) {
                if (slot->buffer != VK_NULL_HANDLE) {
                    vkDestroyBuffer(device->logical, slot->buffer, NULL);
                }
                if (slot->memory != VK_NULL_HANDLE) {
                    vkFreeMemory(device->logical, slot->memory, NULL);
                }
            }
        }
        vkDestroyDevice(device->logical, NULL);
    }
    free(device->buffers);
    if (device->instance != VK_NULL_HANDLE) {
        vkDestroyInstance(device->instance, NULL);
    }
    free(device);
}

pl_sg_status pl_sg_vk_buffer_create(pl_sg_vk_device *device,
                                    uint64_t size_bytes,
                                    uint32_t usage,
                                    pl_sg_vk_buffer *buffer) {
    VkBufferUsageFlags vk_usage = 0u;
    VkBufferCreateInfo buffer_info;
    VkMemoryRequirements requirements;
    VkMemoryAllocateInfo allocation_info;
    VkBuffer vk_buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkResult result;
    uint32_t type_index;
    uint32_t memory_flags;
    uint32_t i;
    uint32_t slot_index = PL_SG_VK_BUFFER_SLOTS;
    if (device == NULL || buffer == NULL || size_bytes == 0u ||
        size_bytes > (uint64_t)SIZE_MAX) {
        return PL_SG_ERR_ARGUMENT;
    }
    *buffer = 0u;
    if ((usage & PL_SG_VK_BUFFER_STORAGE) != 0u) vk_usage |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    if ((usage & PL_SG_VK_BUFFER_VERTEX) != 0u) vk_usage |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    if ((usage & PL_SG_VK_BUFFER_INDEX) != 0u) vk_usage |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
    if ((usage & PL_SG_VK_BUFFER_UNIFORM) != 0u) vk_usage |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    if ((usage & PL_SG_VK_BUFFER_TRANSFER_SOURCE) != 0u) vk_usage |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    if ((usage & PL_SG_VK_BUFFER_TRANSFER_DESTINATION) != 0u) vk_usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    if (vk_usage == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    for (i = 0u; i < PL_SG_VK_BUFFER_SLOTS; ++i) {
        if (device->buffers[i].active == 0u) {
            slot_index = i;
            break;
        }
    }
    if (slot_index >= PL_SG_VK_BUFFER_SLOTS) {
        return PL_SG_ERR_CAPACITY;
    }
    (void)memset(&buffer_info, 0, sizeof(buffer_info));
    buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    buffer_info.size = (VkDeviceSize)size_bytes;
    buffer_info.usage = vk_usage;
    buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    result = vkCreateBuffer(device->logical, &buffer_info, NULL, &vk_buffer);
    if (result != VK_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    vkGetBufferMemoryRequirements(device->logical, vk_buffer, &requirements);
    if (device->device_local_bytes != 0u &&
        ((uint64_t)requirements.size > device->device_local_bytes ||
         device->allocated_bytes > device->device_local_bytes -
                                   (uint64_t)requirements.size)) {
        vkDestroyBuffer(device->logical, vk_buffer, NULL);
        return PL_SG_ERR_BUDGET;
    }
    if (!pl_sg_vk_find_memory_type(device, requirements.memoryTypeBits, 0u,
                                   VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                   &type_index, &memory_flags)) {
        vkDestroyBuffer(device->logical, vk_buffer, NULL);
        return PL_SG_ERR_UNSUPPORTED;
    }
    (void)memset(&allocation_info, 0, sizeof(allocation_info));
    allocation_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation_info.allocationSize = requirements.size;
    allocation_info.memoryTypeIndex = type_index;
    result = vkAllocateMemory(device->logical, &allocation_info, NULL, &memory);
    if (result != VK_SUCCESS) {
        vkDestroyBuffer(device->logical, vk_buffer, NULL);
        return PL_SG_ERR_BUDGET;
    }
    result = vkBindBufferMemory(device->logical, vk_buffer, memory, 0u);
    if (result != VK_SUCCESS) {
        vkFreeMemory(device->logical, memory, NULL);
        vkDestroyBuffer(device->logical, vk_buffer, NULL);
        return PL_SG_ERR_DEVICE;
    }
    if (device->buffers[slot_index].generation == UINT32_MAX) {
        vkFreeMemory(device->logical, memory, NULL);
        vkDestroyBuffer(device->logical, vk_buffer, NULL);
        return PL_SG_ERR_CAPACITY;
    }
    device->buffers[slot_index].generation += 1u;
    if (device->buffers[slot_index].generation == 0u) {
        device->buffers[slot_index].generation = 1u;
    }
    device->buffers[slot_index].buffer = vk_buffer;
    device->buffers[slot_index].memory = memory;
    device->buffers[slot_index].size = requirements.size;
    device->buffers[slot_index].memory_type = type_index;
    device->buffers[slot_index].memory_flags = memory_flags;
    device->buffers[slot_index].active = 1u;
    device->allocated_bytes += (uint64_t)requirements.size;
    *buffer = pl_sg_vk_make_handle(slot_index, device->buffers[slot_index].generation);
    return PL_SG_OK;
}

pl_sg_status pl_sg_vk_buffer_destroy(pl_sg_vk_device *device,
                                     pl_sg_vk_buffer buffer) {
    pl_sg_vk_buffer_slot *slot = pl_sg_vk_get_buffer(device, buffer);
    if (slot == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (slot->buffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(device->logical, slot->buffer, NULL);
    }
    if (slot->memory != VK_NULL_HANDLE) {
        vkFreeMemory(device->logical, slot->memory, NULL);
    }
    device->allocated_bytes -= (uint64_t)slot->size;
    slot->buffer = VK_NULL_HANDLE;
    slot->memory = VK_NULL_HANDLE;
    slot->size = 0u;
    slot->active = 0u;
    return PL_SG_OK;
}

static pl_sg_status pl_sg_vk_transfer(pl_sg_vk_device *device,
                                      pl_sg_vk_buffer buffer,
                                      void *host_data, size_t bytes,
                                      int upload) {
    pl_sg_vk_buffer_slot *target = pl_sg_vk_get_buffer(device, buffer);
    pl_sg_vk_raw_buffer staging;
    VkBufferUsageFlags usage = upload ? VK_BUFFER_USAGE_TRANSFER_SRC_BIT
                                      : VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    void *mapped = NULL;
    VkMappedMemoryRange range;
    VkResult result;
    pl_sg_status status;
    if (target == NULL || host_data == NULL || bytes == 0u ||
        (VkDeviceSize)bytes > target->size) {
        return PL_SG_ERR_ARGUMENT;
    }
    status = pl_sg_vk_raw_buffer_create(device, (VkDeviceSize)bytes, usage,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &staging);
    if (status != PL_SG_OK) {
        return status;
    }
    result = vkMapMemory(device->logical, staging.memory, 0u,
                         VK_WHOLE_SIZE, 0u, &mapped);
    if (result != VK_SUCCESS) {
        pl_sg_vk_raw_buffer_destroy(device, &staging);
        return PL_SG_ERR_DEVICE;
    }
    if (upload != 0) {
        (void)memcpy(mapped, host_data, bytes);
        if ((staging.memory_flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) == 0u) {
            (void)memset(&range, 0, sizeof(range));
            range.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
            range.memory = staging.memory;
            range.offset = 0u;
            range.size = VK_WHOLE_SIZE;
            result = vkFlushMappedMemoryRanges(device->logical, 1u, &range);
            if (result != VK_SUCCESS) {
                vkUnmapMemory(device->logical, staging.memory);
                pl_sg_vk_raw_buffer_destroy(device, &staging);
                return PL_SG_ERR_DEVICE;
            }
        }
        vkUnmapMemory(device->logical, staging.memory);
        status = pl_sg_vk_copy_command(device, staging.buffer, target->buffer,
                                       (VkDeviceSize)bytes);
    } else {
        status = pl_sg_vk_copy_command(device, target->buffer, staging.buffer,
                                       (VkDeviceSize)bytes);
        if (status == PL_SG_OK) {
            if ((staging.memory_flags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) == 0u) {
                (void)memset(&range, 0, sizeof(range));
                range.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
                range.memory = staging.memory;
                range.offset = 0u;
                range.size = VK_WHOLE_SIZE;
                result = vkInvalidateMappedMemoryRanges(device->logical, 1u, &range);
                if (result != VK_SUCCESS) {
                    vkUnmapMemory(device->logical, staging.memory);
                    pl_sg_vk_raw_buffer_destroy(device, &staging);
                    return PL_SG_ERR_DEVICE;
                }
            }
            (void)memcpy(host_data, mapped, bytes);
        }
        vkUnmapMemory(device->logical, staging.memory);
    }
    pl_sg_vk_raw_buffer_destroy(device, &staging);
    return status;
}

pl_sg_status pl_sg_vk_buffer_upload(pl_sg_vk_device *device,
                                    pl_sg_vk_buffer buffer,
                                    const void *source, size_t bytes) {
    return pl_sg_vk_transfer(device, buffer, (void *)source, bytes, 1);
}

pl_sg_status pl_sg_vk_buffer_download(pl_sg_vk_device *device,
                                      pl_sg_vk_buffer buffer,
                                      void *destination, size_t bytes) {
    return pl_sg_vk_transfer(device, buffer, destination, bytes, 0);
}

uint64_t pl_sg_vk_device_local_bytes(const pl_sg_vk_device *device) {
    return device == NULL ? 0u : device->device_local_bytes;
}
