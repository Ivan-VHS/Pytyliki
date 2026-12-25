#ifndef PYTYLIKI_SYSTEM_TOOLS_H
#define PYTYLIKI_SYSTEM_TOOLS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PT_SYSTEM_PROGRAM_COUNT 563u
#define PT_SYSTEM_TOOL_MAX_INPUT (16u * 1024u * 1024u)
#define PT_SYSTEM_TOOL_MAX_HEX_BYTES 4096u

typedef struct pt_system_program {
    const char *id;
    const char *slug;
    const char *name;
    const char *domain;
    const char *summary;
    const char *maturity_status;
} pt_system_program;

typedef struct pt_text_stats {
    size_t bytes;
    size_t lines;
    size_t words;
    size_t longest_line;
} pt_text_stats;

size_t pt_system_program_count(void);
const pt_system_program *pt_system_program_at(size_t index);
const pt_system_program *pt_system_program_find(const char *slug);
int pt_system_program_catalog_validate(void);

uint32_t pt_system_crc32(const void *data, size_t length);
int pt_system_text_measure(const uint8_t *data, size_t length, pt_text_stats *stats);
int pt_system_utf8_validate(const uint8_t *data, size_t length, size_t *error_offset);
int pt_system_path_normalize(const char *input, char *output, size_t capacity);
int pt_system_hex_dump(const uint8_t *data, size_t length, char *output, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif
