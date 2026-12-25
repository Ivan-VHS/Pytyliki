#include "softgpu_vram.h"

#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define PL_SG_VRAM_INITIALIZED UINT32_C(0x5652414d)

typedef struct {
    uint8_t *bytes;
    uint32_t owner_slot_plus_one;
} pl_sg_vram_page;

typedef struct {
    uint32_t generation;
    uint32_t first_page;
    uint32_t page_count;
    uint32_t in_use;
    uint64_t size_bytes;
} pl_sg_vram_record;

static int manager_valid(const pl_sg_vram_manager *manager) {
    return manager != NULL &&
           manager->abi_version == PL_SG_VRAM_ABI_VERSION &&
           manager->struct_size == (uint32_t)sizeof(*manager) &&
           manager->initialized == PL_SG_VRAM_INITIALIZED &&
           manager->pages != NULL && manager->allocations != NULL &&
           manager->page_count > 0u &&
           manager->logical_capacity_bytes <= PL_SG_VRAM_MAX_LOGICAL_BYTES &&
           manager->host_budget_bytes > 0u &&
           manager->committed_host_bytes <= manager->host_budget_bytes;
}

static pl_sg_vram_record *records_mut(pl_sg_vram_manager *manager) {
    return (pl_sg_vram_record *)manager->allocations;
}

static const pl_sg_vram_record *records_const(const pl_sg_vram_manager *manager) {
    return (const pl_sg_vram_record *)manager->allocations;
}

static pl_sg_vram_page *pages_mut(pl_sg_vram_manager *manager) {
    return (pl_sg_vram_page *)manager->pages;
}

static const pl_sg_vram_page *pages_const(const pl_sg_vram_manager *manager) {
    return (const pl_sg_vram_page *)manager->pages;
}

static pl_sg_vram_record *record_for(pl_sg_vram_manager *manager,
                                     const pl_sg_vram_allocation *allocation) {
    pl_sg_vram_record *record;
    if (!manager_valid(manager) || allocation == NULL ||
        allocation->slot >= PL_SG_VRAM_MAX_ALLOCATIONS) {
        return NULL;
    }
    record = &records_mut(manager)[allocation->slot];
    if (record->in_use == 0u ||
        record->generation != allocation->generation ||
        allocation->offset_bytes !=
            (uint64_t)record->first_page * PL_SG_VRAM_PAGE_BYTES ||
        allocation->size_bytes != record->size_bytes) {
        return NULL;
    }
    return record;
}

static const pl_sg_vram_record *record_for_const(
    const pl_sg_vram_manager *manager,
    const pl_sg_vram_allocation *allocation) {
    const pl_sg_vram_record *record;
    if (!manager_valid(manager) || allocation == NULL ||
        allocation->slot >= PL_SG_VRAM_MAX_ALLOCATIONS) {
        return NULL;
    }
    record = &records_const(manager)[allocation->slot];
    if (record->in_use == 0u ||
        record->generation != allocation->generation ||
        allocation->offset_bytes !=
            (uint64_t)record->first_page * PL_SG_VRAM_PAGE_BYTES ||
        allocation->size_bytes != record->size_bytes) {
        return NULL;
    }
    return record;
}

static int range_valid(const pl_sg_vram_record *record,
                       uint64_t offset_bytes, uint64_t length_bytes) {
    return record != NULL && offset_bytes <= record->size_bytes &&
           length_bytes <= record->size_bytes - offset_bytes;
}

pl_sg_vram_status pl_sg_vram_init(pl_sg_vram_manager *manager,
                                  uint64_t logical_capacity_bytes,
                                  uint64_t host_budget_bytes) {
    uint64_t page_count_64;
    pl_sg_vram_page *pages;
    pl_sg_vram_record *allocations;
    if (manager == NULL) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    if (logical_capacity_bytes == 0u ||
        logical_capacity_bytes > PL_SG_VRAM_MAX_LOGICAL_BYTES ||
        logical_capacity_bytes % PL_SG_VRAM_PAGE_BYTES != 0u ||
        host_budget_bytes == 0u ||
        host_budget_bytes > logical_capacity_bytes) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }
    page_count_64 = logical_capacity_bytes / PL_SG_VRAM_PAGE_BYTES;
    if (page_count_64 > UINT32_MAX ||
        page_count_64 > (uint64_t)(SIZE_MAX / sizeof(*pages))) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }
    pages = (pl_sg_vram_page *)calloc((size_t)page_count_64, sizeof(*pages));
    allocations = (pl_sg_vram_record *)calloc(
        PL_SG_VRAM_MAX_ALLOCATIONS, sizeof(*allocations));
    if (pages == NULL || allocations == NULL) {
        free(pages);
        free(allocations);
        return PL_SG_VRAM_ERR_MEMORY;
    }
    (void)memset(manager, 0, sizeof(*manager));
    manager->abi_version = PL_SG_VRAM_ABI_VERSION;
    manager->struct_size = (uint32_t)sizeof(*manager);
    manager->page_count = (uint32_t)page_count_64;
    manager->logical_capacity_bytes = logical_capacity_bytes;
    manager->host_budget_bytes = host_budget_bytes;
    manager->pages = pages;
    manager->allocations = allocations;
    manager->initialized = PL_SG_VRAM_INITIALIZED;
    return PL_SG_VRAM_OK;
}

void pl_sg_vram_destroy(pl_sg_vram_manager *manager) {
    uint32_t index;
    pl_sg_vram_page *pages;
    if (manager == NULL || manager->initialized != PL_SG_VRAM_INITIALIZED ||
        manager->pages == NULL || manager->allocations == NULL) {
        return;
    }
    pages = pages_mut(manager);
    for (index = 0u; index < manager->page_count; ++index) {
        free(pages[index].bytes);
    }
    free(manager->pages);
    free(manager->allocations);
    (void)memset(manager, 0, sizeof(*manager));
}

pl_sg_vram_status pl_sg_vram_reserve(pl_sg_vram_manager *manager,
                                     uint64_t size_bytes,
                                     pl_sg_vram_allocation *allocation) {
    uint64_t needed_pages_64;
    uint32_t needed_pages;
    uint32_t free_slot = PL_SG_VRAM_MAX_ALLOCATIONS;
    uint32_t first_page = 0u;
    uint32_t run_length = 0u;
    uint32_t index;
    pl_sg_vram_page *pages;
    pl_sg_vram_record *record;
    uint32_t generation;
    if (!manager_valid(manager) || allocation == NULL || size_bytes == 0u) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    if (size_bytes > manager->logical_capacity_bytes ||
        size_bytes > UINT64_MAX - (PL_SG_VRAM_PAGE_BYTES - 1u)) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }
    needed_pages_64 = (size_bytes + PL_SG_VRAM_PAGE_BYTES - 1u) /
                      PL_SG_VRAM_PAGE_BYTES;
    if (needed_pages_64 > manager->page_count) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }
    needed_pages = (uint32_t)needed_pages_64;
    for (index = 0u; index < PL_SG_VRAM_MAX_ALLOCATIONS; ++index) {
        if (records_mut(manager)[index].in_use == 0u) {
            free_slot = index;
            break;
        }
    }
    if (free_slot == PL_SG_VRAM_MAX_ALLOCATIONS) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }

    pages = pages_mut(manager);
    for (index = 0u; index < manager->page_count; ++index) {
        if (pages[index].owner_slot_plus_one == 0u) {
            ++run_length;
            if (run_length == needed_pages) {
                first_page = index + 1u - needed_pages;
                break;
            }
        } else {
            run_length = 0u;
        }
    }
    if (run_length != needed_pages) {
        return PL_SG_VRAM_ERR_CAPACITY;
    }

    record = &records_mut(manager)[free_slot];
    generation = manager->next_generation + 1u;
    if (generation == 0u) {
        generation = 1u;
    }
    manager->next_generation = generation;
    record->generation = generation;
    record->first_page = first_page;
    record->page_count = needed_pages;
    record->in_use = 1u;
    record->size_bytes = size_bytes;
    for (index = 0u; index < needed_pages; ++index) {
        pages[first_page + index].owner_slot_plus_one = free_slot + 1u;
    }
    manager->reserved_bytes +=
        (uint64_t)needed_pages * PL_SG_VRAM_PAGE_BYTES;
    ++manager->allocation_count;

    allocation->slot = free_slot;
    allocation->generation = generation;
    allocation->offset_bytes =
        (uint64_t)first_page * PL_SG_VRAM_PAGE_BYTES;
    allocation->size_bytes = size_bytes;
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_commit(pl_sg_vram_manager *manager,
                                    const pl_sg_vram_allocation *allocation,
                                    uint64_t offset_bytes,
                                    uint64_t length_bytes) {
    pl_sg_vram_record *record = record_for(manager, allocation);
    pl_sg_vram_page *pages;
    uint64_t first_page_64;
    uint64_t last_page_64;
    uint64_t page_index_64;
    size_t new_page_count = 0u;
    size_t pending_index = 0u;
    uint8_t **pending;
    if (record == NULL) {
        return PL_SG_VRAM_ERR_NOT_FOUND;
    }
    if (length_bytes == 0u || !range_valid(record, offset_bytes, length_bytes)) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    first_page_64 = (uint64_t)record->first_page +
                    offset_bytes / PL_SG_VRAM_PAGE_BYTES;
    last_page_64 = (uint64_t)record->first_page +
                   (offset_bytes + length_bytes - 1u) /
                       PL_SG_VRAM_PAGE_BYTES;
    pages = pages_mut(manager);
    for (page_index_64 = first_page_64;
         page_index_64 <= last_page_64; ++page_index_64) {
        if (pages[page_index_64].owner_slot_plus_one != allocation->slot + 1u) {
            return PL_SG_VRAM_ERR_NOT_FOUND;
        }
        if (pages[page_index_64].bytes == NULL) {
            ++new_page_count;
        }
    }
    if (new_page_count == 0u) {
        return PL_SG_VRAM_OK;
    }
    if ((uint64_t)new_page_count >
        (manager->host_budget_bytes - manager->committed_host_bytes) /
            PL_SG_VRAM_PAGE_BYTES) {
        return PL_SG_VRAM_ERR_BUDGET;
    }
    pending = (uint8_t **)calloc(new_page_count, sizeof(*pending));
    if (pending == NULL) {
        return PL_SG_VRAM_ERR_MEMORY;
    }
    for (pending_index = 0u; pending_index < new_page_count; ++pending_index) {
        pending[pending_index] = (uint8_t *)malloc(PL_SG_VRAM_PAGE_BYTES);
        if (pending[pending_index] == NULL) {
            size_t cleanup;
            for (cleanup = 0u; cleanup < pending_index; ++cleanup) {
                free(pending[cleanup]);
            }
            free(pending);
            return PL_SG_VRAM_ERR_MEMORY;
        }
        (void)memset(pending[pending_index], 0, PL_SG_VRAM_PAGE_BYTES);
    }
    pending_index = 0u;
    for (page_index_64 = first_page_64;
         page_index_64 <= last_page_64; ++page_index_64) {
        if (pages[page_index_64].bytes == NULL) {
            pages[page_index_64].bytes = pending[pending_index++];
            manager->committed_host_bytes += PL_SG_VRAM_PAGE_BYTES;
        }
    }
    free(pending);
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_decommit(pl_sg_vram_manager *manager,
                                      const pl_sg_vram_allocation *allocation,
                                      uint64_t offset_bytes,
                                      uint64_t length_bytes) {
    pl_sg_vram_record *record = record_for(manager, allocation);
    pl_sg_vram_page *pages;
    uint64_t first_page_64;
    uint64_t last_page_64;
    uint64_t page_index_64;
    if (record == NULL) {
        return PL_SG_VRAM_ERR_NOT_FOUND;
    }
    if (length_bytes == 0u || !range_valid(record, offset_bytes, length_bytes)) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    first_page_64 = (uint64_t)record->first_page +
                    offset_bytes / PL_SG_VRAM_PAGE_BYTES;
    last_page_64 = (uint64_t)record->first_page +
                   (offset_bytes + length_bytes - 1u) /
                       PL_SG_VRAM_PAGE_BYTES;
    pages = pages_mut(manager);
    for (page_index_64 = first_page_64;
         page_index_64 <= last_page_64; ++page_index_64) {
        if (pages[page_index_64].owner_slot_plus_one != allocation->slot + 1u) {
            return PL_SG_VRAM_ERR_NOT_FOUND;
        }
    }
    for (page_index_64 = first_page_64;
         page_index_64 <= last_page_64; ++page_index_64) {
        if (pages[page_index_64].bytes != NULL) {
            free(pages[page_index_64].bytes);
            pages[page_index_64].bytes = NULL;
            manager->committed_host_bytes -= PL_SG_VRAM_PAGE_BYTES;
        }
    }
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_write(pl_sg_vram_manager *manager,
                                   const pl_sg_vram_allocation *allocation,
                                   uint64_t offset_bytes,
                                   const void *source,
                                   size_t length_bytes) {
    pl_sg_vram_record *record = record_for(manager, allocation);
    uint64_t absolute_offset;
    size_t copied = 0u;
    pl_sg_vram_status status;
    pl_sg_vram_page *pages;
    if (record == NULL) {
        return PL_SG_VRAM_ERR_NOT_FOUND;
    }
    if (length_bytes == 0u) {
        return range_valid(record, offset_bytes, 0u) ?
            PL_SG_VRAM_OK : PL_SG_VRAM_ERR_ARGUMENT;
    }
    if (source == NULL || (uint64_t)length_bytes > record->size_bytes ||
        !range_valid(record, offset_bytes, (uint64_t)length_bytes)) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    status = pl_sg_vram_commit(manager, allocation, offset_bytes,
                               (uint64_t)length_bytes);
    if (status != PL_SG_VRAM_OK) {
        return status;
    }
    absolute_offset = allocation->offset_bytes + offset_bytes;
    pages = pages_mut(manager);
    while (copied < length_bytes) {
        uint64_t page_index = absolute_offset / PL_SG_VRAM_PAGE_BYTES;
        size_t page_offset = (size_t)(absolute_offset % PL_SG_VRAM_PAGE_BYTES);
        size_t chunk = PL_SG_VRAM_PAGE_BYTES - page_offset;
        if (chunk > length_bytes - copied) {
            chunk = length_bytes - copied;
        }
        (void)memcpy(pages[page_index].bytes + page_offset,
                     (const uint8_t *)source + copied, chunk);
        copied += chunk;
        absolute_offset += chunk;
    }
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_read(const pl_sg_vram_manager *manager,
                                  const pl_sg_vram_allocation *allocation,
                                  uint64_t offset_bytes,
                                  void *destination,
                                  size_t length_bytes) {
    const pl_sg_vram_record *record = record_for_const(manager, allocation);
    uint64_t absolute_offset;
    size_t copied = 0u;
    const pl_sg_vram_page *pages;
    if (record == NULL) {
        return PL_SG_VRAM_ERR_NOT_FOUND;
    }
    if (length_bytes == 0u) {
        return range_valid(record, offset_bytes, 0u) ?
            PL_SG_VRAM_OK : PL_SG_VRAM_ERR_ARGUMENT;
    }
    if (destination == NULL || (uint64_t)length_bytes > record->size_bytes ||
        !range_valid(record, offset_bytes, (uint64_t)length_bytes)) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    absolute_offset = allocation->offset_bytes + offset_bytes;
    pages = pages_const(manager);
    while (copied < length_bytes) {
        uint64_t page_index = absolute_offset / PL_SG_VRAM_PAGE_BYTES;
        size_t page_offset = (size_t)(absolute_offset % PL_SG_VRAM_PAGE_BYTES);
        size_t chunk = PL_SG_VRAM_PAGE_BYTES - page_offset;
        if (chunk > length_bytes - copied) {
            chunk = length_bytes - copied;
        }
        if (pages[page_index].bytes == NULL) {
            (void)memset((uint8_t *)destination + copied, 0, chunk);
        } else {
            (void)memcpy((uint8_t *)destination + copied,
                         pages[page_index].bytes + page_offset, chunk);
        }
        copied += chunk;
        absolute_offset += chunk;
    }
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_release(pl_sg_vram_manager *manager,
                                     const pl_sg_vram_allocation *allocation) {
    pl_sg_vram_record *record = record_for(manager, allocation);
    pl_sg_vram_page *pages;
    uint32_t index;
    uint32_t owner;
    if (record == NULL) {
        return PL_SG_VRAM_ERR_NOT_FOUND;
    }
    pages = pages_mut(manager);
    owner = allocation->slot + 1u;
    for (index = record->first_page;
         index < record->first_page + record->page_count; ++index) {
        if (pages[index].owner_slot_plus_one != owner) {
            return PL_SG_VRAM_ERR_NOT_FOUND;
        }
    }
    for (index = record->first_page;
         index < record->first_page + record->page_count; ++index) {
        if (pages[index].bytes != NULL) {
            free(pages[index].bytes);
            pages[index].bytes = NULL;
            manager->committed_host_bytes -= PL_SG_VRAM_PAGE_BYTES;
        }
        pages[index].owner_slot_plus_one = 0u;
    }
    manager->reserved_bytes -=
        (uint64_t)record->page_count * PL_SG_VRAM_PAGE_BYTES;
    --manager->allocation_count;
    record->in_use = 0u;
    record->size_bytes = 0u;
    record->first_page = 0u;
    record->page_count = 0u;
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_query(const pl_sg_vram_manager *manager,
                                   pl_sg_vram_stats *stats) {
    if (!manager_valid(manager) || stats == NULL) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    (void)memset(stats, 0, sizeof(*stats));
    stats->logical_capacity_bytes = manager->logical_capacity_bytes;
    stats->reserved_bytes = manager->reserved_bytes;
    stats->committed_host_bytes = manager->committed_host_bytes;
    stats->host_budget_bytes = manager->host_budget_bytes;
    stats->system_memory_backed_bytes = manager->committed_host_bytes;
    stats->dedicated_vram_bytes = 0u;
    stats->disk_backed_bytes = 0u;
    stats->page_size_bytes = PL_SG_VRAM_PAGE_BYTES;
    stats->allocation_count = manager->allocation_count;
    stats->physical_device_present = 0u;
    stats->hardware_accelerated = 0u;
    stats->host_memory_pinned = 0u;
    return PL_SG_VRAM_OK;
}

pl_sg_vram_status pl_sg_vram_write_report(
    FILE *output, const pl_sg_vram_manager *manager) {
    pl_sg_vram_stats stats;
    if (output == NULL ||
        pl_sg_vram_query(manager, &stats) != PL_SG_VRAM_OK) {
        return PL_SG_VRAM_ERR_ARGUMENT;
    }
    if (fprintf(output,
        "{\n"
        "  \"schema\": \"pytyliki.softgpu-vram-report.v1\",\n"
        "  \"provider\": \"pytyliki-softgpu-vram\",\n"
        "  \"backend\": \"cpu-paged\",\n"
        "  \"backing\": \"pageable_system_memory\",\n"
        "  \"logical_capacity_bytes\": %" PRIu64 ",\n"
        "  \"reserved_bytes\": %" PRIu64 ",\n"
        "  \"committed_host_bytes\": %" PRIu64 ",\n"
        "  \"host_budget_bytes\": %" PRIu64 ",\n"
        "  \"system_memory_backed_bytes\": %" PRIu64 ",\n"
        "  \"dedicated_vram_bytes\": 0,\n"
        "  \"disk_backed_bytes\": 0,\n"
        "  \"page_size_bytes\": %u,\n"
        "  \"allocation_count\": %u,\n"
        "  \"physical_device_present\": false,\n"
        "  \"hardware_accelerated\": false,\n"
        "  \"host_memory_pinned\": false,\n"
        "  \"controls_performed\": false\n"
        "}\n",
        stats.logical_capacity_bytes, stats.reserved_bytes,
        stats.committed_host_bytes, stats.host_budget_bytes,
        stats.system_memory_backed_bytes, stats.page_size_bytes,
        stats.allocation_count) < 0) {
        return PL_SG_VRAM_ERR_IO;
    }
    return PL_SG_VRAM_OK;
}

const char *pl_sg_vram_status_name(pl_sg_vram_status status) {
    switch (status) {
        case PL_SG_VRAM_OK: return "ok";
        case PL_SG_VRAM_ERR_ARGUMENT: return "argument error";
        case PL_SG_VRAM_ERR_CAPACITY: return "capacity error";
        case PL_SG_VRAM_ERR_BUDGET: return "host-memory budget exceeded";
        case PL_SG_VRAM_ERR_MEMORY: return "host allocation failed";
        case PL_SG_VRAM_ERR_NOT_FOUND: return "allocation not found";
        case PL_SG_VRAM_ERR_IO: return "report output error";
        default: return "unknown error";
    }
}
