#include "softgpu_cuda_compat.h"
#include "softgpu_cpu.h"

#include <stdatomic.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void *base;
    size_t size;
} pl_sg_cuda_allocation;

struct pl_sg_cuda_compat_runtime {
    uint32_t abi_version;
    uint32_t allocation_limit;
    uint64_t memory_budget_bytes;
    uint64_t allocated_bytes;
    pl_sg_cuda_allocation *allocations;
};

static int pl_sg_cuda_runtime_valid(const pl_sg_cuda_compat_runtime *runtime) {
    return runtime != NULL &&
           runtime->abi_version == PL_SG_CUDA_COMPAT_ABI_VERSION &&
           runtime->allocations != NULL &&
           runtime->allocation_limit > 0u;
}

static size_t pl_sg_cuda_find_slot(const pl_sg_cuda_compat_runtime *runtime) {
    uint32_t i;
    for (i = 0u; i < runtime->allocation_limit; ++i) {
        if (runtime->allocations[i].base == NULL) {
            return (size_t)i;
        }
    }
    return (size_t)runtime->allocation_limit;
}

static int pl_sg_cuda_range_owned(const pl_sg_cuda_compat_runtime *runtime,
                                  const void *pointer, size_t bytes) {
    uintptr_t address;
    uint32_t i;
    if (pointer == NULL || bytes == 0u) {
        return 0;
    }
    address = (uintptr_t)pointer;
    if (address > UINTPTR_MAX - bytes) {
        return 0;
    }
    for (i = 0u; i < runtime->allocation_limit; ++i) {
        const pl_sg_cuda_allocation *allocation = &runtime->allocations[i];
        uintptr_t base;
        if (allocation->base == NULL) {
            continue;
        }
        base = (uintptr_t)allocation->base;
        if (address >= base && address - base <= allocation->size &&
            bytes <= allocation->size - (size_t)(address - base)) {
            return 1;
        }
    }
    return 0;
}

pl_sg_status pl_sg_cuda_compat_create(uint64_t memory_budget_bytes,
                                      uint32_t allocation_limit,
                                      pl_sg_cuda_compat_runtime **runtime) {
    pl_sg_cuda_compat_runtime *created;
    if (runtime == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    *runtime = NULL;
    if (memory_budget_bytes == 0u || allocation_limit == 0u ||
        allocation_limit > PL_SG_CUDA_COMPAT_MAX_ALLOCATIONS ||
        memory_budget_bytes > (uint64_t)SIZE_MAX) {
        return PL_SG_ERR_ARGUMENT;
    }
    created = (pl_sg_cuda_compat_runtime *)calloc(1u, sizeof(*created));
    if (created == NULL) {
        return PL_SG_ERR_BUDGET;
    }
    created->allocations = (pl_sg_cuda_allocation *)calloc(
        allocation_limit, sizeof(*created->allocations));
    if (created->allocations == NULL) {
        free(created);
        return PL_SG_ERR_BUDGET;
    }
    created->abi_version = PL_SG_CUDA_COMPAT_ABI_VERSION;
    created->allocation_limit = allocation_limit;
    created->memory_budget_bytes = memory_budget_bytes;
    *runtime = created;
    return PL_SG_OK;
}

void pl_sg_cuda_compat_destroy(pl_sg_cuda_compat_runtime *runtime) {
    uint32_t i;
    if (!pl_sg_cuda_runtime_valid(runtime)) {
        return;
    }
    for (i = 0u; i < runtime->allocation_limit; ++i) {
        free(runtime->allocations[i].base);
        runtime->allocations[i].base = NULL;
        runtime->allocations[i].size = 0u;
    }
    free(runtime->allocations);
    runtime->allocations = NULL;
    runtime->abi_version = 0u;
    free(runtime);
}

pl_sg_status pl_sg_cuda_compat_malloc(pl_sg_cuda_compat_runtime *runtime,
                                      size_t bytes, void **device_pointer) {
    size_t slot;
    void *allocation;
    if (!pl_sg_cuda_runtime_valid(runtime) || device_pointer == NULL ||
        bytes == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    *device_pointer = NULL;
    if ((uint64_t)bytes > runtime->memory_budget_bytes ||
        runtime->allocated_bytes > runtime->memory_budget_bytes -
                                   (uint64_t)bytes) {
        return PL_SG_ERR_BUDGET;
    }
    slot = pl_sg_cuda_find_slot(runtime);
    if (slot >= runtime->allocation_limit) {
        return PL_SG_ERR_CAPACITY;
    }
    allocation = malloc(bytes);
    if (allocation == NULL) {
        return PL_SG_ERR_BUDGET;
    }
    runtime->allocations[slot].base = allocation;
    runtime->allocations[slot].size = bytes;
    runtime->allocated_bytes += (uint64_t)bytes;
    *device_pointer = allocation;
    return PL_SG_OK;
}

pl_sg_status pl_sg_cuda_compat_free(pl_sg_cuda_compat_runtime *runtime,
                                    void *device_pointer) {
    uint32_t i;
    if (!pl_sg_cuda_runtime_valid(runtime) || device_pointer == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    for (i = 0u; i < runtime->allocation_limit; ++i) {
        pl_sg_cuda_allocation *allocation = &runtime->allocations[i];
        if (allocation->base == device_pointer) {
            runtime->allocated_bytes -= (uint64_t)allocation->size;
            free(allocation->base);
            allocation->base = NULL;
            allocation->size = 0u;
            return PL_SG_OK;
        }
    }
    return PL_SG_ERR_ARGUMENT;
}

pl_sg_status pl_sg_cuda_compat_memcpy(pl_sg_cuda_compat_runtime *runtime,
                                      void *destination,
                                      const void *source,
                                      size_t bytes,
                                      pl_sg_cuda_copy_kind kind) {
    int destination_device;
    int source_device;
    if (!pl_sg_cuda_runtime_valid(runtime) || destination == NULL ||
        source == NULL || bytes == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    destination_device = pl_sg_cuda_range_owned(runtime, destination, bytes);
    source_device = pl_sg_cuda_range_owned(runtime, source, bytes);
    switch (kind) {
        case PL_SG_CUDA_COPY_HOST_TO_DEVICE:
            if (!destination_device || source_device) {
                return PL_SG_ERR_ARGUMENT;
            }
            break;
        case PL_SG_CUDA_COPY_DEVICE_TO_HOST:
            if (destination_device || !source_device) {
                return PL_SG_ERR_ARGUMENT;
            }
            break;
        case PL_SG_CUDA_COPY_DEVICE_TO_DEVICE:
            if (!destination_device || !source_device) {
                return PL_SG_ERR_ARGUMENT;
            }
            break;
        default:
            return PL_SG_ERR_ARGUMENT;
    }
    (void)memcpy(destination, source, bytes);
    return PL_SG_OK;
}

typedef struct {
    pl_sg_cuda_host_kernel_fn kernel;
    void *user_data;
    size_t total_threads;
} pl_sg_cuda_launch;

static void pl_sg_cuda_launch_range(size_t begin, size_t end, void *opaque) {
    pl_sg_cuda_launch *launch = (pl_sg_cuda_launch *)opaque;
    size_t id;
    for (id = begin; id < end; ++id) {
        launch->kernel(launch->user_data, id, launch->total_threads);
    }
}

pl_sg_status pl_sg_cuda_compat_launch_1d(pl_sg_cuda_compat_runtime *runtime,
                                         size_t grid_size,
                                         size_t block_size,
                                         uint32_t worker_limit,
                                         pl_sg_cuda_host_kernel_fn kernel,
                                         void *user_data) {
    size_t total_threads;
    pl_sg_cuda_launch launch;
    if (!pl_sg_cuda_runtime_valid(runtime) || kernel == NULL ||
        grid_size == 0u || block_size == 0u ||
        grid_size > SIZE_MAX / block_size) {
        return PL_SG_ERR_ARGUMENT;
    }
    total_threads = grid_size * block_size;
    if (total_threads > (size_t)PL_SG_MAX_SCALAR_OPERATIONS) {
        return PL_SG_ERR_CAPACITY;
    }
    launch.kernel = kernel;
    launch.user_data = user_data;
    launch.total_threads = total_threads;
    if (pl_sg_parallel_for(total_threads, 256u, worker_limit,
                           pl_sg_cuda_launch_range, &launch, NULL) != PL_SG_OK) {
        return PL_SG_ERR_THREAD;
    }
    return PL_SG_OK;
}

pl_sg_status pl_sg_cuda_compat_synchronize(pl_sg_cuda_compat_runtime *runtime) {
    if (!pl_sg_cuda_runtime_valid(runtime)) {
        return PL_SG_ERR_ARGUMENT;
    }
    atomic_thread_fence(memory_order_seq_cst);
    return PL_SG_OK;
}

uint64_t pl_sg_cuda_compat_allocated_bytes(
    const pl_sg_cuda_compat_runtime *runtime) {
    return pl_sg_cuda_runtime_valid(runtime) ? runtime->allocated_bytes : 0u;
}
