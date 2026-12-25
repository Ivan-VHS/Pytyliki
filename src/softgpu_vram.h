#ifndef PYTYLIKI_SOFTGPU_VRAM_H
#define PYTYLIKI_SOFTGPU_VRAM_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_VRAM_ABI_VERSION 1u
#define PL_SG_VRAM_PAGE_BYTES UINT32_C(65536)
#define PL_SG_VRAM_MAX_LOGICAL_BYTES UINT64_C(34359738368)
#define PL_SG_VRAM_MAX_ALLOCATIONS 4096u

typedef enum {
    PL_SG_VRAM_OK = 0,
    PL_SG_VRAM_ERR_ARGUMENT = -1,
    PL_SG_VRAM_ERR_CAPACITY = -2,
    PL_SG_VRAM_ERR_BUDGET = -3,
    PL_SG_VRAM_ERR_MEMORY = -4,
    PL_SG_VRAM_ERR_NOT_FOUND = -5,
    PL_SG_VRAM_ERR_IO = -6
} pl_sg_vram_status;

/* The public manager is an owning handle. Do not copy it after init. */
typedef struct {
    uint32_t abi_version;
    uint32_t struct_size;
    uint32_t page_count;
    uint32_t allocation_count;
    uint32_t next_generation;
    uint32_t initialized;
    uint64_t logical_capacity_bytes;
    uint64_t host_budget_bytes;
    uint64_t reserved_bytes;
    uint64_t committed_host_bytes;
    void *pages;
    void *allocations;
} pl_sg_vram_manager;

typedef struct {
    uint32_t slot;
    uint32_t generation;
    uint64_t offset_bytes;
    uint64_t size_bytes;
} pl_sg_vram_allocation;

typedef struct {
    uint64_t logical_capacity_bytes;
    uint64_t reserved_bytes;
    uint64_t committed_host_bytes;
    uint64_t host_budget_bytes;
    uint64_t system_memory_backed_bytes;
    uint64_t dedicated_vram_bytes;
    uint64_t disk_backed_bytes;
    uint32_t page_size_bytes;
    uint32_t allocation_count;
    uint32_t physical_device_present;
    uint32_t hardware_accelerated;
    uint32_t host_memory_pinned;
} pl_sg_vram_stats;

/* Reserves a sparse software-resource offset pool. This is not an OS GPUVA,
 * a driver mapping, or physical VRAM. No 32 GiB block is allocated.
 * host_budget_bytes limits pageable host-memory backing as pages are committed. */
pl_sg_vram_status pl_sg_vram_init(pl_sg_vram_manager *manager,
                                  uint64_t logical_capacity_bytes,
                                  uint64_t host_budget_bytes);
void pl_sg_vram_destroy(pl_sg_vram_manager *manager);

/* Allocation ranges are page-aligned internally; size_bytes is the usable size. */
pl_sg_vram_status pl_sg_vram_reserve(pl_sg_vram_manager *manager,
                                     uint64_t size_bytes,
                                     pl_sg_vram_allocation *allocation);
pl_sg_vram_status pl_sg_vram_commit(pl_sg_vram_manager *manager,
                                    const pl_sg_vram_allocation *allocation,
                                    uint64_t offset_bytes,
                                    uint64_t length_bytes);
pl_sg_vram_status pl_sg_vram_decommit(pl_sg_vram_manager *manager,
                                      const pl_sg_vram_allocation *allocation,
                                      uint64_t offset_bytes,
                                      uint64_t length_bytes);
pl_sg_vram_status pl_sg_vram_write(pl_sg_vram_manager *manager,
                                   const pl_sg_vram_allocation *allocation,
                                   uint64_t offset_bytes,
                                   const void *source,
                                   size_t length_bytes);
pl_sg_vram_status pl_sg_vram_read(const pl_sg_vram_manager *manager,
                                  const pl_sg_vram_allocation *allocation,
                                  uint64_t offset_bytes,
                                  void *destination,
                                  size_t length_bytes);
pl_sg_vram_status pl_sg_vram_release(pl_sg_vram_manager *manager,
                                     const pl_sg_vram_allocation *allocation);
pl_sg_vram_status pl_sg_vram_query(const pl_sg_vram_manager *manager,
                                   pl_sg_vram_stats *stats);

/* Emits measured manager counters. It never reports system RAM as dedicated VRAM. */
pl_sg_vram_status pl_sg_vram_write_report(FILE *output,
                                          const pl_sg_vram_manager *manager);
const char *pl_sg_vram_status_name(pl_sg_vram_status status);

#ifdef __cplusplus
}
#endif

#endif
