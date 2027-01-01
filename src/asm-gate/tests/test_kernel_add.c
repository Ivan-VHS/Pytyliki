#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef uint64_t (*add_function)(uint64_t left, uint64_t right);

extern uint64_t ivhs_asm_add_nasm(uint64_t left, uint64_t right);

struct add_case {
    uint64_t left;
    uint64_t right;
    uint64_t expected;
};

int main(void)
{
    static const struct add_case cases[] = {
        {0U, 0U, 0U},
        {1U, 1U, 2U},
        {20U, 22U, 42U},
        {UINT64_MAX, 1U, 0U},
        {UINT64_MAX, UINT64_MAX, UINT64_MAX - 1U},
        {UINT64_C(0x8000000000000000), UINT64_C(0x8000000000000000), 0U}
    };
    volatile add_function call_add = ivhs_asm_add_nasm;

    for (size_t index = 0U; index < sizeof(cases) / sizeof(cases[0]); ++index) {
        const uint64_t actual = call_add(cases[index].left, cases[index].right);
        if (actual != cases[index].expected) {
            (void)fprintf(stderr,
                          "case %zu failed: %" PRIu64 " + %" PRIu64
                          " returned %" PRIu64 ", expected %" PRIu64 "\n",
                          index,
                          cases[index].left,
                          cases[index].right,
                          actual,
                          cases[index].expected);
            return 1;
        }
    }

    (void)puts("PASS: NASM add ABI and uint64_t wraparound vectors");
    return 0;
}
