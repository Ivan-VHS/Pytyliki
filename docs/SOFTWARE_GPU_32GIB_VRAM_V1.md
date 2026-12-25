# Sparse 32 GiB virtual VRAM manager v1

## Native implementation

The native C11 manager is implemented in src/softgpu_vram.c and exposed by src/softgpu_vram.h. It is linked into the existing pytyliki_softgpu library. The allocation granularity is 64 KiB; the maximum logical pool is 34,359,738,368 bytes (32 GiB).

The manager implements:
- sparse logical address-space reservation without allocating a contiguous 32 GiB block;
- contiguous logical resource offsets with slot/generation checks (not OS GPU virtual addresses);
- on-demand page commitment using pageable process system memory;
- bounded host-memory commitment under a caller-supplied budget;
- cross-page read/write operations;
- demand-zero reads for uncommitted/decommitted pages;
- decommit and release with host-memory accounting;
- machine-readable counters with dedicated VRAM and hardware flags fixed to zero/false.

A 32 GiB logical pool needs only a small page-descriptor table at initialization. Data pages are allocated only when a caller commits or writes to them. If a host allocation fails, the operation returns an explicit error; the library never silently increases the budget or substitutes disk storage.

## Example

~~~c
#include <pytyliki/softgpu_vram.h>

pl_sg_vram_manager vram = {0};
pl_sg_vram_allocation texture;
pl_sg_vram_stats stats;

if (pl_sg_vram_init(&vram,
        PL_SG_VRAM_MAX_LOGICAL_BYTES,
        UINT64_C(2) * 1024u * 1024u * 1024u) != PL_SG_VRAM_OK) {
    return 1;
}
if (pl_sg_vram_reserve(&vram, UINT64_C(256) * 1024u * 1024u,
                       &texture) != PL_SG_VRAM_OK) {
    pl_sg_vram_destroy(&vram);
    return 1;
}

/* Reads from uncommitted pages return zero; writes commit host pages. */
if (pl_sg_vram_write(&vram, &texture, 0u, pixels, pixel_bytes) != PL_SG_VRAM_OK) {
    pl_sg_vram_release(&vram, &texture);
    pl_sg_vram_destroy(&vram);
    return 1;
}
(void)pl_sg_vram_query(&vram, &stats);
/* stats.logical_capacity_bytes == 32 GiB; stats.dedicated_vram_bytes == 0. */

pl_sg_vram_release(&vram, &texture);
pl_sg_vram_destroy(&vram);
~~~

The caller must choose host_budget_bytes conservatively using the OS memory-pressure/availability signals. The manager enforces that configured cap but does not independently reserve RAM from the kernel, pin pages, or prevent the OS from swapping them.

## Build and conformance

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release -R 'pytyliki-softgpu-vram-v1' --output-on-failure
~~~

The test reserves 32 GiB logically while committing at most two 64 KiB pages. It verifies cross-page writes, demand-zero reads, budget rejection, decommit, release, stale allocation handles and the report's explicit no-hardware fields.

## Physical boundary

This module does not create physical GDDR/HBM, a PCIe endpoint, DMA, MMIO access, or a display driver. It does not claim that spare motherboard diodes/transistors can be repurposed. The 32 GiB figure is a software-managed resource-pool capacity inside this library. It is not exposed as OS/driver GPU virtual addresses. Committed storage remains pageable system RAM. Existing CPU SIMD instructions and available CPU cores can accelerate software rasterization/compute in later backend work, but they do not increase memory capacity or bandwidth to that of a discrete GPU.
