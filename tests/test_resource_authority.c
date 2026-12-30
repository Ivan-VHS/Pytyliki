#include "resource_authority.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>
static void build_model(pl_resource_model *model, pl_resource_device *device,
                        pl_resource_address_space *space,
                        pl_resource_memory_region *region) {
    *device = (pl_resource_device){7u, 4u};
    *space = (pl_resource_address_space){1u, PL_RESOURCE_SPACE_DEVICE_BAR,
        32u, PL_RESOURCE_OWNER_DEVICE, 7u};
    *region = (pl_resource_memory_region){2u, 1u, UINT64_C(0x4000), 4096u,
        4096u, PL_RESOURCE_PERMISSION_READ | PL_RESOURCE_PERMISSION_WRITE,
        PL_RESOURCE_OWNER_DEVICE, 7u};
    memset(model, 0, sizeof(*model));
    model->generation = 4u;
    model->device_count = 1u; model->devices = device;
    model->space_count = 1u; model->spaces = space;
    model->region_count = 1u; model->regions = region;
}
static pl_resource_lease make_lease(void) {
    const pl_resource_lease lease = {
        PL_RESOURCE_LEASE_VERSION, 4u, 2u, PL_RESOURCE_PERMISSION_READ,
        64u, 512u, 1000u, 2u
    };
    return lease;
}
int main(void) {
    pl_resource_model model;
    pl_resource_device device;
    pl_resource_address_space space;
    pl_resource_memory_region region;
    pl_resource_authority_error error;
    pl_resource_lease lease;
    build_model(&model, &device, &space, &region);
    lease = make_lease();
    assert(pl_resource_lease_consume(&model, &lease, 64u, 16u,
        PL_RESOURCE_PERMISSION_READ, 10u, &error) == PL_RESOURCE_AUTHORITY_OK);
    assert(lease.operations_remaining == 1u);
    assert(pl_resource_lease_consume(&model, &lease, 64u, 4u,
        PL_RESOURCE_PERMISSION_WRITE, 10u, &error) == PL_RESOURCE_AUTHORITY_ACCESS_DENIED);
    assert(lease.operations_remaining == 1u);
    assert(pl_resource_lease_consume(&model, &lease, 570u, 16u,
        PL_RESOURCE_PERMISSION_READ, 10u, &error) == PL_RESOURCE_AUTHORITY_OUT_OF_RANGE);
    assert(lease.operations_remaining == 1u);
    assert(pl_resource_lease_consume(&model, &lease, 64u, 4u,
        PL_RESOURCE_PERMISSION_READ, 1000u, &error) == PL_RESOURCE_AUTHORITY_EXPIRED);
    assert(lease.operations_remaining == 1u);
    lease.expires_at = 2000u;
    assert(pl_resource_lease_consume(&model, &lease, 64u, 4u,
        PL_RESOURCE_PERMISSION_READ, 1000u, &error) == PL_RESOURCE_AUTHORITY_OK);
    assert(lease.operations_remaining == 0u);
    assert(pl_resource_lease_consume(&model, &lease, 64u, 4u,
        PL_RESOURCE_PERMISSION_READ, 1000u, &error) == PL_RESOURCE_AUTHORITY_QUOTA_EXCEEDED);
    lease = make_lease();
    lease.model_generation = 3u;
    assert(pl_resource_lease_consume(&model, &lease, 64u, 4u,
        PL_RESOURCE_PERMISSION_READ, 10u, &error) == PL_RESOURCE_AUTHORITY_STALE_GENERATION);
    assert(strcmp(pl_resource_authority_status_name(PL_RESOURCE_AUTHORITY_OK), "ok") == 0);
    return 0;
}
