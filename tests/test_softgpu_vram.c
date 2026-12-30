#include "softgpu_vram.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void test_sparse_32gib_address_space(void) {
    const uint64_t page = PL_SG_VRAM_PAGE_BYTES;
    pl_sg_vram_manager manager;
    pl_sg_vram_allocation allocation;
    pl_sg_vram_stats stats;
    const uint8_t input[4] = {0x11u, 0x22u, 0x33u, 0x44u};
    uint8_t output[4] = {0xffu, 0xffu, 0xffu, 0xffu};
    uint8_t zeros[4] = {0xffu, 0xffu, 0xffu, 0xffu};
    FILE *report;
    char report_text[2048];
    size_t count;

    assert(pl_sg_vram_init(&manager, PL_SG_VRAM_MAX_LOGICAL_BYTES,
                           page * 2u) == PL_SG_VRAM_OK);
    assert(pl_sg_vram_reserve(&manager, page * 3u,
                              &allocation) == PL_SG_VRAM_OK);
    assert(pl_sg_vram_query(&manager, &stats) == PL_SG_VRAM_OK);
    assert(stats.logical_capacity_bytes == UINT64_C(34359738368));
    assert(stats.reserved_bytes == page * 3u);
    assert(stats.committed_host_bytes == 0u);
    assert(stats.dedicated_vram_bytes == 0u);
    assert(stats.hardware_accelerated == 0u);

    /* An uncommitted read is demand-zero and consumes no host memory. */
    assert(pl_sg_vram_read(&manager, &allocation, 0u,
                           zeros, sizeof(zeros)) == PL_SG_VRAM_OK);
    assert(zeros[0] == 0u && zeros[3] == 0u);

    /* A write straddling a page boundary commits exactly two host pages. */
    assert(pl_sg_vram_write(&manager, &allocation, page - 2u,
                            input, sizeof(input)) == PL_SG_VRAM_OK);
    assert(pl_sg_vram_read(&manager, &allocation, page - 2u,
                           output, sizeof(output)) == PL_SG_VRAM_OK);
    assert(memcmp(input, output, sizeof(input)) == 0);
    assert(pl_sg_vram_query(&manager, &stats) == PL_SG_VRAM_OK);
    assert(stats.committed_host_bytes == page * 2u);
    assert(stats.system_memory_backed_bytes == page * 2u);

    /* A third page cannot be committed beyond the caller's explicit budget. */
    assert(pl_sg_vram_commit(&manager, &allocation, page * 2u, 1u) ==
           PL_SG_VRAM_ERR_BUDGET);

    /* Decommit drops backing; later reads return zero-filled bytes. */
    assert(pl_sg_vram_decommit(&manager, &allocation, 0u, page * 2u) ==
           PL_SG_VRAM_OK);
    assert(pl_sg_vram_read(&manager, &allocation, page - 2u,
                           output, sizeof(output)) == PL_SG_VRAM_OK);
    assert(output[0] == 0u && output[3] == 0u);
    assert(pl_sg_vram_query(&manager, &stats) == PL_SG_VRAM_OK);
    assert(stats.committed_host_bytes == 0u);

    assert(pl_sg_vram_commit(&manager, &allocation, page * 2u, 1u) ==
           PL_SG_VRAM_OK);
    assert(pl_sg_vram_release(&manager, &allocation) == PL_SG_VRAM_OK);
    assert(pl_sg_vram_read(&manager, &allocation, 0u,
                           output, sizeof(output)) == PL_SG_VRAM_ERR_NOT_FOUND);
    assert(pl_sg_vram_query(&manager, &stats) == PL_SG_VRAM_OK);
    assert(stats.reserved_bytes == 0u && stats.committed_host_bytes == 0u);
    assert(stats.allocation_count == 0u);

    report = tmpfile();
    assert(report != NULL);
    /* The report is checked before the allocation is destroyed. */
    assert(pl_sg_vram_reserve(&manager, page, &allocation) == PL_SG_VRAM_OK);
    assert(pl_sg_vram_write_report(report, &manager) == PL_SG_VRAM_OK);
    assert(fflush(report) == 0 && fseek(report, 0L, SEEK_SET) == 0);
    count = fread(report_text, 1u, sizeof(report_text) - 1u, report);
    report_text[count] = '\0';
    assert(strstr(report_text, "pytyliki.softgpu-vram-report.v1") != NULL);
    assert(strstr(report_text, "\"dedicated_vram_bytes\": 0") != NULL);
    assert(strstr(report_text, "\"hardware_accelerated\": false") != NULL);
    assert(fclose(report) == 0);
    pl_sg_vram_destroy(&manager);
}

static void test_reject_invalid_capacity_and_budget(void) {
    pl_sg_vram_manager manager;
    assert(pl_sg_vram_init(&manager, 1u, 1u) == PL_SG_VRAM_ERR_CAPACITY);
    assert(pl_sg_vram_init(&manager, PL_SG_VRAM_MAX_LOGICAL_BYTES + 1u,
                           1u) == PL_SG_VRAM_ERR_CAPACITY);
    assert(pl_sg_vram_init(&manager, PL_SG_VRAM_PAGE_BYTES,
                           PL_SG_VRAM_PAGE_BYTES * 2u) ==
           PL_SG_VRAM_ERR_CAPACITY);
}

int main(void) {
    test_sparse_32gib_address_space();
    test_reject_invalid_capacity_and_budget();
    puts("Pytyliki sparse 32 GiB virtual VRAM tests passed.");
    return 0;
}
