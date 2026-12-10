#ifndef PYTYLIKI_RESOURCE_AUTHORITY_H
#define PYTYLIKI_RESOURCE_AUTHORITY_H
#include <stdint.h>
#include "hardware_resource.h"
#ifdef __cplusplus
extern "C" {
#endif
#define PL_RESOURCE_LEASE_VERSION 1u
typedef struct pl_resource_lease {
    uint32_t version;
    uint32_t model_generation;
    uint32_t region_id;
    uint32_t permissions;
    uint64_t offset;
    uint64_t length;
    uint64_t expires_at;
    uint64_t operations_remaining;
} pl_resource_lease;
typedef enum pl_resource_authority_status {
    PL_RESOURCE_AUTHORITY_OK = 0,
    PL_RESOURCE_AUTHORITY_INVALID_ARGUMENT,
    PL_RESOURCE_AUTHORITY_INVALID_MODEL,
    PL_RESOURCE_AUTHORITY_STALE_GENERATION,
    PL_RESOURCE_AUTHORITY_REGION_NOT_FOUND,
    PL_RESOURCE_AUTHORITY_INVALID_PERMISSION,
    PL_RESOURCE_AUTHORITY_ACCESS_DENIED,
    PL_RESOURCE_AUTHORITY_OUT_OF_RANGE,
    PL_RESOURCE_AUTHORITY_EXPIRED,
    PL_RESOURCE_AUTHORITY_QUOTA_EXCEEDED
} pl_resource_authority_status;
typedef struct pl_resource_authority_error {
    pl_resource_authority_status status;
    uint32_t region_id;
    uint64_t requested_permissions;
    char message[128];
} pl_resource_authority_error;
/* Validates one bounded access. Success consumes one operation; failure leaves
 * the lease unchanged. This performs no MMIO, DMA, register access or I/O.
 * Shared leases require caller-provided synchronization. */
pl_resource_authority_status pl_resource_lease_consume(
    const pl_resource_model *model, pl_resource_lease *lease,
    uint64_t access_offset, uint64_t access_length,
    uint32_t requested_permissions, uint64_t now_ticks,
    pl_resource_authority_error *error);
const char *pl_resource_authority_status_name(pl_resource_authority_status status);
#ifdef __cplusplus
}
#endif
#endif
