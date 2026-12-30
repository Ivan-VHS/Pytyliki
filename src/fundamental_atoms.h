#ifndef PYTYLIKI_FUNDAMENTAL_ATOMS_H
#define PYTYLIKI_FUNDAMENTAL_ATOMS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_FA_ATOM_COUNT 136u

/* Zero-based ordinal lookup. find returns -1 when the ID is unknown. */
size_t pl_fa_atom_count(void);
const char *pl_fa_atom_id(size_t index);
int pl_fa_atom_find(const char *atom_id);

/* Checked operations return 0 on success and -1 on invalid input.
 * UTF-8 validation returns 1 for valid input, 0 for malformed input,
 * and -1 when its pointer/length pair is invalid.
 * Atom lookup returns a zero-based index or -1 when it is unknown. */
int pl_fa_mask_u64(unsigned offset, unsigned width, uint64_t *mask);
int pl_fa_extract_u64(uint64_t value, unsigned offset, unsigned width,
                      uint64_t *result);
int pl_fa_rotate_left_u64(uint64_t value, unsigned amount, unsigned width,
                          uint64_t *result);
unsigned pl_fa_popcount_u64(uint64_t value);
unsigned pl_fa_clz_u64(uint64_t value);
unsigned pl_fa_ctz_u64(uint64_t value);
int pl_fa_bswap(uint64_t value, unsigned byte_count, uint64_t *result);
int pl_fa_utf8_validate(const uint8_t *data, size_t length);
int pl_fa_decode_vlq(const uint8_t *data, size_t length,
                     uint64_t *value, size_t *consumed);

#ifdef __cplusplus
}
#endif

#endif
