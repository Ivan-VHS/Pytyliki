#include "checked_add.h"

#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "FAIL: %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            return EXIT_FAILURE;                                               \
        }                                                                       \
    } while (0)

int main(void)
{
    uint64_t out = UINT64_C(0xDEADBEEF);

    CHECK(asm_add_checked(UINT64_C(1), UINT64_C(2), NULL) ==
          PYTYLIKI_ASM_ADD_INVALID_ARGUMENT);

    CHECK(asm_add_checked(UINT64_C(100), UINT64_C(23), &out) ==
          PYTYLIKI_ASM_ADD_OK);
    CHECK(out == UINT64_C(123));

    CHECK(asm_add_checked(UINT64_C(0), UINT64_C(0), &out) ==
          PYTYLIKI_ASM_ADD_OK);
    CHECK(out == UINT64_C(0));

    CHECK(asm_add_checked(UINT64_MAX, UINT64_C(0), &out) ==
          PYTYLIKI_ASM_ADD_OK);
    CHECK(out == UINT64_MAX);

    out = UINT64_C(0xDEADBEEF);
    CHECK(asm_add_checked(UINT64_MAX, UINT64_C(1), &out) ==
          PYTYLIKI_ASM_ADD_OVERFLOW);
    CHECK(out == UINT64_C(0xDEADBEEF));

    CHECK(asm_add_checked(UINT64_MAX - UINT64_C(7), UINT64_C(7), &out) ==
          PYTYLIKI_ASM_ADD_OK);
    CHECK(out == UINT64_MAX);

    uint64_t successful_cases = 0;
    uint64_t overflow_cases = 0;
    for (uint64_t index = 0; index < UINT64_C(100000); ++index) {
        const uint64_t lhs =
            (index + UINT64_C(1)) * UINT64_C(0x9E3779B97F4A7C15);
        const uint64_t rhs =
            (index ^ UINT64_C(0xA5A5A5A5A5A5A5A5)) *
            UINT64_C(0xD6E8FEB86659FD93);
        const int expected_overflow = (UINT64_MAX - lhs < rhs) ? 1 : 0;
        uint64_t actual = UINT64_C(0xC0FFEE);
        const int status = asm_add_checked(lhs, rhs, &actual);

        CHECK(status == expected_overflow);
        if (expected_overflow != 0) {
            ++overflow_cases;
            CHECK(actual == UINT64_C(0xC0FFEE));
        } else {
            ++successful_cases;
            CHECK(actual == lhs + rhs);
        }
    }
    CHECK(successful_cases > 0);
    CHECK(overflow_cases > 0);

    puts("PASS: Pytyliki x86_64 checked-add ABI (100000 mixed differential cases)");
    return EXIT_SUCCESS;
}
