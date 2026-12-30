#include "pytyliki/checked.h"

#include <stddef.h>

pl_checked_status_t pl_checked_add_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out) {
    if (out == NULL) return PL_CHECKED_INVALID_ARGUMENT;
    if (lhs > UINT64_MAX - rhs) return PL_CHECKED_OVERFLOW;
    *out = lhs + rhs;
    return PL_CHECKED_OK;
}

pl_checked_status_t pl_checked_sub_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out) {
    if (out == NULL) return PL_CHECKED_INVALID_ARGUMENT;
    if (lhs < rhs) return PL_CHECKED_OVERFLOW;
    *out = lhs - rhs;
    return PL_CHECKED_OK;
}

pl_checked_status_t pl_checked_mul_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out) {
    if (out == NULL) return PL_CHECKED_INVALID_ARGUMENT;
    if (lhs != 0u && rhs > UINT64_MAX / lhs)
        return PL_CHECKED_OVERFLOW;
    *out = lhs * rhs;
    return PL_CHECKED_OK;
}

pl_checked_status_t pl_checked_div_u64(uint64_t lhs, uint64_t rhs,
                                       uint64_t *out) {
    if (out == NULL) return PL_CHECKED_INVALID_ARGUMENT;
    if (rhs == 0u) return PL_CHECKED_DIVIDE_BY_ZERO;
    *out = lhs / rhs;
    return PL_CHECKED_OK;
}

uint64_t pl_wrapping_add_u64(uint64_t lhs, uint64_t rhs) {
    return lhs + rhs;
}

uint64_t pl_wrapping_sub_u64(uint64_t lhs, uint64_t rhs) {
    return lhs - rhs;
}

uint64_t pl_wrapping_mul_u64(uint64_t lhs, uint64_t rhs) {
    return lhs * rhs;
}

uint64_t pl_saturating_add_u64(uint64_t lhs, uint64_t rhs) {
    uint64_t result;
    return pl_checked_add_u64(lhs, rhs, &result) == PL_CHECKED_OK
        ? result : UINT64_MAX;
}

uint64_t pl_saturating_sub_u64(uint64_t lhs, uint64_t rhs) {
    return lhs < rhs ? 0u : lhs - rhs;
}

uint64_t pl_saturating_mul_u64(uint64_t lhs, uint64_t rhs) {
    uint64_t result;
    return pl_checked_mul_u64(lhs, rhs, &result) == PL_CHECKED_OK
        ? result : UINT64_MAX;
}

const char *pl_checked_status_string(pl_checked_status_t status) {
    switch (status) {
    case PL_CHECKED_OK:
        return "success";
    case PL_CHECKED_INVALID_ARGUMENT:
        return "invalid argument";
    case PL_CHECKED_OVERFLOW:
        return "unsigned arithmetic overflow";
    case PL_CHECKED_DIVIDE_BY_ZERO:
        return "division by zero";
    default:
        return "unknown checked arithmetic status";
    }
}
