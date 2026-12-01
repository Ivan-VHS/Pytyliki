#include "kremniy_elf64.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    uint8_t first[KREMNIY_ELF64_PROBE_SIZE];
    uint8_t second[KREMNIY_ELF64_PROBE_SIZE];
    size_t first_size = 0u;
    size_t second_size = 0u;

    assert(kremniy_emit_probe_elf64(first, sizeof(first), &first_size) ==
           KREMNIY_ELF64_OK);
    assert(kremniy_emit_probe_elf64(second, sizeof(second), &second_size) ==
           KREMNIY_ELF64_OK);
    assert(first_size == KREMNIY_ELF64_PROBE_SIZE);
    assert(second_size == first_size);
    assert(memcmp(first, second, first_size) == 0);
    assert(first[0] == 0x7fu && first[1] == (uint8_t)'E' &&
           first[2] == (uint8_t)'L' && first[3] == (uint8_t)'F');
    assert(first[4] == 2u && first[5] == 1u);
    assert(first[18] == 62u && first[19] == 0u);
    assert(kremniy_emit_probe_elf64(first, 16u, &first_size) ==
           KREMNIY_ELF64_BUFFER_TOO_SMALL);
    assert(kremniy_emit_probe_elf64(NULL, sizeof(first), &first_size) ==
           KREMNIY_ELF64_INVALID_ARGUMENT);
    assert(strcmp(kremniy_elf64_status_code(KREMNIY_ELF64_OK),
                  "KREMNIY-ELF64-0000") == 0);

    puts("Pytyliki KREMNIY ELF64 writer tests passed");
    return 0;
}
