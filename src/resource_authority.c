#include "resource_authority.h"
#include <stdio.h>
#include <string.h>
static pl_resource_authority_status reject(
    pl_resource_authority_error *error, pl_resource_authority_status status,
    uint32_t region_id, uint64_t permissions, const char *message) {
    if (error != NULL) {
        error->status = status;
        error->region_id = region_id;
        error->requested_permissions = permissions;
        (void)snprintf(error->message, sizeof error->message, "%s", message);
    }
    return status;
}
static const pl_resource_memory_region *find_region(
    const pl_resource_model *model, uint32_t region_id) {
    size_t index;
    for (index = 0u; index < model->region_count; ++index)
        if (model->regions[index].id == region_id) return &model->regions[index];
    return NULL;
}
pl_resource_authority_status pl_resource_lease_consume(
    const pl_resource_model *model, pl_resource_lease *lease,
    uint64_t access_offset, uint64_t access_length,
    uint32_t requested_permissions, uint64_t now_ticks,
    pl_resource_authority_error *error) {
    const pl_resource_memory_region *region;
    pl_resource_error model_error;
    const uint32_t known_permissions = PL_RESOURCE_PERMISSION_ALL;
    if (error != NULL) memset(error, 0, sizeof(*error));
    if (model == NULL || lease == NULL || lease->version != PL_RESOURCE_LEASE_VERSION ||
        model->generation == 0u || lease->region_id == 0u ||
        access_length == 0u || requested_permissions == 0u ||
        lease->permissions == 0u || lease->expires_at == 0u)
        return reject(error, PL_RESOURCE_AUTHORITY_INVALID_ARGUMENT,
                      lease == NULL ? 0u : lease->region_id, requested_permissions,
                      "lease or access request is malformed");
    if ((requested_permissions & ~known_permissions) != 0u ||
        (lease->permissions & ~known_permissions) != 0u)
        return reject(error, PL_RESOURCE_AUTHORITY_INVALID_PERMISSION,
                      lease->region_id, requested_permissions,
                      "lease or request contains unknown permission bits");
    if (model->generation != lease->model_generation)
        return reject(error, PL_RESOURCE_AUTHORITY_STALE_GENERATION,
                      lease->region_id, requested_permissions,
                      "lease belongs to a different resource snapshot");
    if (pl_resource_model_validate(model, &model_error) != PL_RESOURCE_OK)
        return reject(error, PL_RESOURCE_AUTHORITY_INVALID_MODEL,
                      lease->region_id, requested_permissions,
                      "resource model failed structural validation");
    region = find_region(model, lease->region_id);
    if (region == NULL)
        return reject(error, PL_RESOURCE_AUTHORITY_REGION_NOT_FOUND,
                      lease->region_id, requested_permissions,
                      "lease references a missing resource region");
    if ((lease->permissions & ~region->permissions) != 0u ||
        (requested_permissions & lease->permissions) != requested_permissions ||
        (requested_permissions & region->permissions) != requested_permissions)
        return reject(error, PL_RESOURCE_AUTHORITY_ACCESS_DENIED,
                      lease->region_id, requested_permissions,
                      "requested access exceeds the lease or region permissions");
    if (lease->offset > region->length || lease->length == 0u ||
        lease->length > region->length - lease->offset ||
        access_offset < lease->offset ||
        access_offset - lease->offset > lease->length ||
        access_length > lease->length - (access_offset - lease->offset))
        return reject(error, PL_RESOURCE_AUTHORITY_OUT_OF_RANGE,
                      lease->region_id, requested_permissions,
                      "access is outside the leased region span");
    if (now_ticks >= lease->expires_at)
        return reject(error, PL_RESOURCE_AUTHORITY_EXPIRED,
                      lease->region_id, requested_permissions, "lease has expired");
    if (lease->operations_remaining == 0u)
        return reject(error, PL_RESOURCE_AUTHORITY_QUOTA_EXCEEDED,
                      lease->region_id, requested_permissions, "lease operation quota is exhausted");
    --lease->operations_remaining;
    return PL_RESOURCE_AUTHORITY_OK;
}
const char *pl_resource_authority_status_name(pl_resource_authority_status status) {
    switch (status) {
        case PL_RESOURCE_AUTHORITY_OK: return "ok";
        case PL_RESOURCE_AUTHORITY_INVALID_ARGUMENT: return "invalid argument";
        case PL_RESOURCE_AUTHORITY_INVALID_MODEL: return "invalid model";
        case PL_RESOURCE_AUTHORITY_STALE_GENERATION: return "stale generation";
        case PL_RESOURCE_AUTHORITY_REGION_NOT_FOUND: return "region not found";
        case PL_RESOURCE_AUTHORITY_INVALID_PERMISSION: return "invalid permission";
        case PL_RESOURCE_AUTHORITY_ACCESS_DENIED: return "access denied";
        case PL_RESOURCE_AUTHORITY_OUT_OF_RANGE: return "out of range";
        case PL_RESOURCE_AUTHORITY_EXPIRED: return "expired";
        case PL_RESOURCE_AUTHORITY_QUOTA_EXCEEDED: return "quota exceeded";
        default: return "unknown authority status";
    }
}
