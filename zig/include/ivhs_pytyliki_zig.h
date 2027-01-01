#ifndef IVHS_PYTYLIKI_ZIG_H
#define IVHS_PYTYLIKI_ZIG_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* ABI v1: 0 success, 1 null output, 2 division by zero, 3 signed overflow. */
uint32_t ivhs_pytyliki_zig_abi_version(void);
uint8_t ivhs_pytyliki_checked_divide_i64(int64_t numerator, int64_t denominator, int64_t *out);
#ifdef __cplusplus
}
#endif
#endif
