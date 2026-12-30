#ifndef PYTYLIKI_ASM_X86_64_CHECKED_ADD_H
#define PYTYLIKI_ASM_X86_64_CHECKED_ADD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum pytyliki_asm_add_status {
    PYTYLIKI_ASM_ADD_OK = 0,
    PYTYLIKI_ASM_ADD_OVERFLOW = 1,
    PYTYLIKI_ASM_ADD_INVALID_ARGUMENT = 2
} pytyliki_asm_add_status;

/* Output is unchanged for null pointers and overflow. */
int asm_add_checked(uint64_t lhs, uint64_t rhs, uint64_t *out_value);

#ifdef __cplusplus
}
#endif

#endif
