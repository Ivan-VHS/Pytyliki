#ifndef PYTYLIKI_CHECKED_H
#define PYTYLIKI_CHECKED_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_CHECKED_ARITHMETIC_ABI_VERSION 1u

typedef enum pl_checked_status {
    PL_CHECKED_OK = 0,
    PL_CHECKED_INVALID_ARGUMENT = 1,
    PL_CHECKED_OVERFLOW = 2,
    PL_CHECKED_DIVIDE_BY_ZERO = 3
} pl_checked_status_t;

/* Checked operations leave *out unchanged on every failure.
 * A NULL output pointer is always PL_CHECKED_INVALID_ARGUMENT. */
pl_checked_status_t pl_checked_add_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out);
pl_checked_status_t pl_checked_sub_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out);
pl_checked_status_t pl_checked_mul_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out);
pl_checked_status_t pl_checked_div_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out);

/* Unsigned wrapping is defined modulo 2^64 by the C language. */
uint64_t pl_wrapping_add_u64(uint64_t lhs, uint64_t rhs);
uint64_t pl_wrapping_sub_u64(uint64_t lhs, uint64_t rhs);
uint64_t pl_wrapping_mul_u64(uint64_t lhs, uint64_t rhs);

/* Saturating operations clamp to the unsigned range [0, UINT64_MAX]. */
uint64_t pl_saturating_add_u64(uint64_t lhs, uint64_t rhs);
uint64_t pl_saturating_sub_u64(uint64_t lhs, uint64_t rhs);
uint64_t pl_saturating_mul_u64(uint64_t lhs, uint64_t rhs);

const char *pl_checked_status_string(pl_checked_status_t status);

#ifdef __cplusplus
}
#endif

#endif
