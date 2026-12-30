#include "softgpu_hip_driver.h"

#include <hip/hip_runtime_api.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pl_sg_hip_driver {
    int device_index;
    hipModule_t module;
    hipDeviceProp_t properties;
};

static pl_sg_status pl_sg_hip_result(hipError_t result) {
    if (result == hipSuccess) return PL_SG_OK;
    if (result == hipErrorOutOfMemory) return PL_SG_ERR_BUDGET;
    return PL_SG_ERR_DEVICE;
}

static pl_sg_status pl_sg_hip_make_current(pl_sg_hip_driver *driver) {
    if (driver == NULL || driver->device_index < 0) return PL_SG_ERR_ARGUMENT;
    return pl_sg_hip_result(hipSetDevice(driver->device_index));
}

pl_sg_status pl_sg_hip_driver_open(uint32_t device_index,
                                  pl_sg_hip_driver **driver,
                                  pl_sg_hip_device_info *info) {
    int device_count = 0;
    int runtime_version = 0;
    int driver_version = 0;
    hipDeviceProp_t properties;
    pl_sg_hip_driver *created;
    hipError_t result;

    if (driver == NULL || info == NULL || device_index > (uint32_t)INT_MAX) {
        return PL_SG_ERR_ARGUMENT;
    }
    *driver = NULL;
    (void)memset(info, 0, sizeof(*info));
    result = hipGetDeviceCount(&device_count);
    if (result != hipSuccess || device_count <= 0 ||
        device_index >= (uint32_t)device_count) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    result = hipGetDeviceProperties(&properties, (int)device_index);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    result = hipSetDevice((int)device_index);
    if (result != hipSuccess) return pl_sg_hip_result(result);

    created = (pl_sg_hip_driver *)calloc(1u, sizeof(*created));
    if (created == NULL) return PL_SG_ERR_BUDGET;
    created->device_index = (int)device_index;
    created->properties = properties;

    (void)snprintf(info->name, sizeof(info->name), "%s", properties.name);
#if defined(__HIP_PLATFORM_AMD__)
    (void)snprintf(info->architecture, sizeof(info->architecture), "%s",
                   properties.gcnArchName);
#else
    (void)snprintf(info->architecture, sizeof(info->architecture), "%s",
                   "HIP-compatible device");
#endif
    info->multiprocessor_count = properties.multiProcessorCount > 0
        ? (uint32_t)properties.multiProcessorCount : 0u;
    info->wavefront_size = properties.warpSize > 0
        ? (uint32_t)properties.warpSize : 0u;
    info->total_device_memory_bytes = (uint64_t)properties.totalGlobalMem;
    if (hipDriverGetVersion(&driver_version) == hipSuccess && driver_version > 0)
        info->driver_version = (uint32_t)driver_version;
    if (hipRuntimeGetVersion(&runtime_version) == hipSuccess && runtime_version > 0)
        info->runtime_version = (uint32_t)runtime_version;
    *driver = created;
    return PL_SG_OK;
}

void pl_sg_hip_driver_close(pl_sg_hip_driver *driver) {
    if (driver == NULL) return;
    if (driver->device_index >= 0) {
        (void)hipSetDevice(driver->device_index);
        if (driver->module != NULL) (void)hipModuleUnload(driver->module);
        (void)hipDeviceSynchronize();
    }
    free(driver);
}

pl_sg_status pl_sg_hip_driver_alloc(pl_sg_hip_driver *driver,
                                    size_t bytes,
                                    pl_sg_hip_device_pointer *pointer) {
    void *device_pointer = NULL;
    size_t free_bytes = 0u;
    size_t total_bytes = 0u;
    hipError_t result;

    if (pointer == NULL || bytes == 0u ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    *pointer = 0u;
    result = hipMemGetInfo(&free_bytes, &total_bytes);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    if (bytes > free_bytes || bytes > total_bytes) return PL_SG_ERR_BUDGET;
    result = hipMalloc(&device_pointer, bytes);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    *pointer = (uint64_t)(uintptr_t)device_pointer;
    return PL_SG_OK;
}

pl_sg_status pl_sg_hip_driver_free(pl_sg_hip_driver *driver,
                                   pl_sg_hip_device_pointer pointer) {
    if (pointer == 0u || pointer > (uint64_t)UINTPTR_MAX ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    return pl_sg_hip_result(hipFree((void *)(uintptr_t)pointer));
}

pl_sg_status pl_sg_hip_driver_copy_to_device(
    pl_sg_hip_driver *driver, pl_sg_hip_device_pointer destination,
    const void *source, size_t bytes) {
    if (destination == 0u || destination > (uint64_t)UINTPTR_MAX ||
        source == NULL || bytes == 0u ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    return pl_sg_hip_result(hipMemcpy((void *)(uintptr_t)destination, source,
                                     bytes, hipMemcpyHostToDevice));
}

pl_sg_status pl_sg_hip_driver_copy_from_device(
    pl_sg_hip_driver *driver, void *destination,
    pl_sg_hip_device_pointer source, size_t bytes) {
    if (source == 0u || source > (uint64_t)UINTPTR_MAX ||
        destination == NULL || bytes == 0u ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    return pl_sg_hip_result(hipMemcpy(destination, (const void *)(uintptr_t)source,
                                     bytes, hipMemcpyDeviceToHost));
}

pl_sg_status pl_sg_hip_driver_load_code_object(pl_sg_hip_driver *driver,
                                               const char *code_object_path) {
    hipModule_t module = NULL;
    hipError_t result;

    if (code_object_path == NULL || code_object_path[0] == '\0' ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    result = hipModuleLoad(&module, code_object_path);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    if (driver->module != NULL) (void)hipModuleUnload(driver->module);
    driver->module = module;
    return PL_SG_OK;
}

pl_sg_status pl_sg_hip_driver_launch(
    pl_sg_hip_driver *driver, const char *kernel_name,
    uint32_t grid_x, uint32_t grid_y, uint32_t grid_z,
    uint32_t block_x, uint32_t block_y, uint32_t block_z,
    uint32_t shared_memory_bytes, void **kernel_parameters) {
    hipFunction_t function = NULL;
    uint64_t threads_per_block;
    hipError_t result;

    if (driver == NULL || driver->module == NULL ||
        kernel_name == NULL || kernel_name[0] == '\0' ||
        kernel_parameters == NULL || grid_x == 0u || grid_y == 0u ||
        grid_z == 0u || block_x == 0u || block_y == 0u || block_z == 0u ||
        pl_sg_hip_make_current(driver) != PL_SG_OK) return PL_SG_ERR_ARGUMENT;
    if (block_x > (uint32_t)driver->properties.maxThreadsDim[0] ||
        block_y > (uint32_t)driver->properties.maxThreadsDim[1] ||
        block_z > (uint32_t)driver->properties.maxThreadsDim[2] ||
        grid_x > (uint32_t)driver->properties.maxGridSize[0] ||
        grid_y > (uint32_t)driver->properties.maxGridSize[1] ||
        grid_z > (uint32_t)driver->properties.maxGridSize[2] ||
        shared_memory_bytes > (uint32_t)driver->properties.sharedMemPerBlock)
        return PL_SG_ERR_CAPACITY;
    threads_per_block = (uint64_t)block_x * block_y * block_z;
    if (threads_per_block > (uint64_t)driver->properties.maxThreadsPerBlock)
        return PL_SG_ERR_CAPACITY;

    result = hipModuleGetFunction(&function, driver->module, kernel_name);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    result = hipModuleLaunchKernel(function,
                                   grid_x, grid_y, grid_z,
                                   block_x, block_y, block_z,
                                   shared_memory_bytes, (hipStream_t)0,
                                   kernel_parameters, NULL);
    if (result != hipSuccess) return pl_sg_hip_result(result);
    return pl_sg_hip_result(hipDeviceSynchronize());
}
