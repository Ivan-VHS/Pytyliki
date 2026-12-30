#include "fundamental_atoms.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    uint64_t value = 0u;
    size_t consumed = 0u;
    const uint8_t good[] = {0xf0u, 0x9fu, 0x8eu, 0x80u};
    const uint8_t bad[] = {0xc0u, 0x80u};
    const uint8_t vlq[] = {0x81u, 0x00u};

    assert(PL_FA_ATOM_COUNT == 136u);
    assert(pl_fa_atom_count() == 136u);
    assert(strcmp(pl_fa_atom_id(0u), "transistor") == 0);
    assert(strcmp(pl_fa_atom_id(135u), "futex_word") == 0);
    assert(pl_fa_atom_id(136u) == NULL);
    assert(pl_fa_atom_find("futex_word") == 135);
    assert(pl_fa_atom_find("unknown_atom") == -1);
    assert(pl_fa_atom_find(NULL) == -1);
    assert(pl_fa_extract_u64(UINT64_C(0x1234), 8u, 8u, &value) == 0);
    assert(value == UINT64_C(0x12));
    assert(pl_fa_rotate_left_u64(UINT64_C(0x81), 1u, 8u, &value) == 0);
    assert(value == UINT64_C(0x03));
    assert(pl_fa_popcount_u64(UINT64_C(0xf0f0)) == 8u);
    assert(pl_fa_clz_u64(0u) == 64u);
    assert(pl_fa_ctz_u64(0u) == 64u);
    assert(pl_fa_bswap(UINT64_C(0x12345678), 4u, &value) == 0);
    assert(value == UINT64_C(0x78563412));
    assert(pl_fa_utf8_validate(good, sizeof(good)) == 1);
    assert(pl_fa_utf8_validate(bad, sizeof(bad)) == 0);
    assert(pl_fa_decode_vlq(vlq, sizeof(vlq), &value, &consumed) == 0);
    assert(value == UINT64_C(128) && consumed == 2u);
    assert(pl_fa_decode_vlq(vlq, 1u, &value, &consumed) == -1);
    assert(pl_fa_mask_u64(63u, 2u, &value) == -1);
    return 0;
}
