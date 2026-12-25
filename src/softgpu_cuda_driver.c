#include "softgpu_cuda_driver.h"

#include <cuda.h>
#include <stdlib.h>
#include <string.h>

struct pl_sg_cuda_driver {
    CUdevice device;
    CUcontext context;
    CUmodule module;
    uint64_t allocated_bytes;
};

static pl_sg_status pl_sg_cuda_result(CUresult result) {
    return result == CUDA_SUCCESS ? PL_SG_OK : PL_SG_ERR_DEVICE;
}

static pl_sg_status pl_sg_cuda_make_current(pl_sg_cuda_driver *driver) {
    if (driver == NULL || driver->context == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    return pl_sg_cuda_result(cuCtxSetCurrent(driver->context));
}

pl_sg_status pl_sg_cuda_driver_open(uint32_t device_index,
                                   pl_sg_cuda_driver **driver,
                                   pl_sg_cuda_device_info *info) {
    CUresult result;
    CUdevice device;
    CUcontext context = NULL;
    pl_sg_cuda_driver *created;
    int device_count = 0;
    int value = 0;
    char name[PL_SG_CUDA_DRIVER_NAME_CAPACITY];
    size_t total_memory = 0u;
    if (driver == NULL || info == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    *driver = NULL;
    (void)memset(info, 0, sizeof(*info));
    result = cuInit(0u);
    if (result != CUDA_SUCCESS) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    result = cuDeviceGetCount(&device_count);
    if (result != CUDA_SUCCESS || device_count <= 0 ||
        device_index >= (uint32_t)device_count) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    result = cuDeviceGet(&device, (int)device_index);
    if (result != CUDA_SUCCESS ||
        cuDeviceGetName(name, (int)sizeof(name), device) != CUDA_SUCCESS ||
        cuDeviceTotalMem(&total_memory, device) != CUDA_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    result = cuCtxCreate(&context, 0u, device);
    if (result != CUDA_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    created = (pl_sg_cuda_driver *)calloc(1u, sizeof(*created));
    if (created == NULL) {
        (void)cuCtxDestroy(context);
        return PL_SG_ERR_BUDGET;
    }
    created->device = device;
    created->context = context;
    (void)strncpy(info->name, name, sizeof(info->name) - 1u);
    (void)cuDeviceGetAttribute(&value, CU_DEVICE_ATTRIBUTE_COMPUTE_CAPABILITY_MAJOR, device);
    info->compute_major = value < 0 ? 0u : (uint32_t)value;
    (void)cuDeviceGetAttribute(&value, CU_DEVICE_ATTRIBUTE_COMPUTE_CAPABILITY_MINOR, device);
    info->compute_minor = value < 0 ? 0u : (uint32_t)value;
    (void)cuDeviceGetAttribute(&value, CU_DEVICE_ATTRIBUTE_MULTIPROCESSOR_COUNT, device);
    info->multiprocessor_count = value < 0 ? 0u : (uint32_t)value;
    (void)cuDeviceGetAttribute(&value, CU_DEVICE_ATTRIBUTE_WARP_SIZE, device);
    info->warp_size = value < 0 ? 0u : (uint32_t)value;
    info->total_device_memory_bytes = (uint64_t)total_memory;
    (void)cuDriverGetVersion(&value);
    info->driver_version = value < 0 ? 0u : (uint32_t)value;
    (void)cuCtxSetCurrent(context);
    {
        unsigned int api_version = 0u;
        (void)cuCtxGetApiVersion(context, &api_version);
        info->context_api_version = (uint32_t)api_version;
    }
    *driver = created;
    return PL_SG_OK;
}

void pl_sg_cuda_driver_close(pl_sg_cuda_driver *driver) {
    if (driver == NULL) {
        return;
    }
    if (driver->context != NULL) {
        (void)cuCtxSetCurrent(driver->context);
        if (driver->module != NULL) {
            (void)cuModuleUnload(driver->module);
        }
        (void)cuCtxDestroy(driver->context);
    }
    free(driver);
}

pl_sg_status pl_sg_cuda_driver_alloc(pl_sg_cuda_driver *driver,
                                     size_t bytes,
                                     pl_sg_cuda_device_pointer *pointer) {
    CUdeviceptr device_pointer = 0u;
    if (pointer == NULL || bytes == 0u ||
        pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    *pointer = 0u;
    if (cuMemAlloc(&device_pointer, bytes) != CUDA_SUCCESS) {
        return PL_SG_ERR_BUDGET;
    }
    driver->allocated_bytes += (uint64_t)bytes;
    *pointer = (pl_sg_cuda_device_pointer)device_pointer;
    return PL_SG_OK;
}

pl_sg_status pl_sg_cuda_driver_free(pl_sg_cuda_driver *driver,
                                    pl_sg_cuda_device_pointer pointer) {
    CUresult result;
    if (pointer == 0u || pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    result = cuMemFree((CUdeviceptr)pointer);
    return pl_sg_cuda_result(result);
}

pl_sg_status pl_sg_cuda_driver_copy_to_device(
    pl_sg_cuda_driver *driver, pl_sg_cuda_device_pointer destination,
    const void *source, size_t bytes) {
    if (destination == 0u || source == NULL || bytes == 0u ||
        pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    return pl_sg_cuda_result(cuMemcpyHtoD((CUdeviceptr)destination, source, bytes));
}

pl_sg_status pl_sg_cuda_driver_copy_from_device(
    pl_sg_cuda_driver *driver, void *destination,
    pl_sg_cuda_device_pointer source, size_t bytes) {
    if (source == 0u || destination == NULL || bytes == 0u ||
        pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    return pl_sg_cuda_result(cuMemcpyDtoH(destination, (CUdeviceptr)source, bytes));
}

pl_sg_status pl_sg_cuda_driver_load_ptx(pl_sg_cuda_driver *driver,
                                        const char *ptx_path) {
    CUmodule module = NULL;
    if (ptx_path == NULL || ptx_path[0] == '\0' ||
        pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (cuModuleLoad(&module, ptx_path) != CUDA_SUCCESS) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    if (driver->module != NULL) {
        (void)cuModuleUnload(driver->module);
    }
    driver->module = module;
    return PL_SG_OK;
}

pl_sg_status pl_sg_cuda_driver_launch(
    pl_sg_cuda_driver *driver, const char *kernel_name,
    uint32_t grid_x, uint32_t grid_y, uint32_t grid_z,
    uint32_t block_x, uint32_t block_y, uint32_t block_z,
    uint32_t shared_memory_bytes, void **kernel_parameters) {
    CUfunction function = NULL;
    CUresult result;
    if (driver == NULL || driver->module == NULL || kernel_name == NULL ||
        kernel_name[0] == '\0' || kernel_parameters == NULL ||
        grid_x == 0u || grid_y == 0u || grid_z == 0u ||
        block_x == 0u || block_y == 0u || block_z == 0u ||
        pl_sg_cuda_make_current(driver) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    result = cuModuleGetFunction(&function, driver->module, kernel_name);
    if (result != CUDA_SUCCESS) {
        return PL_SG_ERR_UNSUPPORTED;
    }
    result = cuLaunchKernel(function,
                            grid_x, grid_y, grid_z,
                            block_x, block_y, block_z,
                            shared_memory_bytes, NULL,
                            kernel_parameters, NULL);
    if (result != CUDA_SUCCESS) {
        return PL_SG_ERR_DEVICE;
    }
    return pl_sg_cuda_result(cuCtxSynchronize());
}
