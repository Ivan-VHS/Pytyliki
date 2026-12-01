#ifndef PYTYLIKI_KREMNIY_ELF64_H
#define PYTYLIKI_KREMNIY_ELF64_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KREMNIY_ELF64_PROBE_SIZE ((size_t)528u)

typedef enum {
    KREMNIY_ELF64_OK = 0,
    KREMNIY_ELF64_INVALID_ARGUMENT = 1,
    KREMNIY_ELF64_BUFFER_TOO_SMALL = 2
} kremniy_elf64_status;

/* Emit a deterministic ELF64 ET_REL probe with one x86-64 function symbol.
   Output storage is caller-owned; this routine performs no allocation. */
kremniy_elf64_status kremniy_emit_probe_elf64(uint8_t *output,
                                              size_t capacity,
                                              size_t *written);

const char *kremniy_elf64_status_code(kremniy_elf64_status status);

#ifdef __cplusplus
}
#endif

#endif
