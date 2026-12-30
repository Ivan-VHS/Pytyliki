#include "pytyliki/system_tools.h"

#include <stdio.h>
#include <string.h>

static int check(int condition, const char *message)
{
    if (!condition) fprintf(stderr, "FAIL: %s\n", message);
    return condition;
}

int main(void)
{
    static const uint8_t sample[] = "one two\nthree\n";
    static const uint8_t utf8_valid[] = {0x44u, 0xd0u, 0xb0u, 0xd0u, 0xba};
    static const uint8_t utf8_invalid[] = {0xc0u, 0xafu};
    static const uint8_t utf8_surrogate[] = {0xedu, 0xa0u, 0x80u};
    static const uint8_t utf8_truncated[] = {0xf0u, 0x9fu, 0x92u};
    static const uint8_t utf8_bad_tail[] = {0xe2u, 0x28u, 0xa1u};
    pt_text_stats stats;
    size_t error_offset = 0u;
    char path[128];
    char dump[256];
    size_t index;
    int ok = 1;

    ok &= check(pt_system_program_count() == 563u, "catalog contains exactly 563 entries");
    ok &= check(pt_system_program_catalog_validate(), "catalog IDs and slugs are unique and ordered");
    ok &= check(pt_system_program_find("measure_text_stream") != NULL, "text stats command is registered");
    ok &= check(pt_system_program_find("not-a-real-tool") == NULL, "unknown command is not resolved");
    ok &= check(pt_system_program_at(563u) == NULL, "out-of-range index is rejected");
    for (index = 0u; index < pt_system_program_count(); ++index) {
        const pt_system_program *program = pt_system_program_at(index);
        ok &= check(program != NULL && program->id != NULL && program->slug != NULL, "catalog slot is valid");
    }

    ok &= check(pt_system_crc32("123456789", 9u) == UINT32_C(0xcbf43926), "CRC32 reference vector");
    ok &= check(pt_system_crc32(NULL, 0u) == 0u, "empty CRC32 vector is stable");
    ok &= check(pt_system_text_measure(sample, sizeof(sample) - 1u, &stats), "text measurement succeeds");
    ok &= check(stats.bytes == sizeof(sample) - 1u && stats.lines == 2u && stats.words == 3u && stats.longest_line == 7u,
                "text metrics are deterministic");
    ok &= check(!pt_system_text_measure(NULL, 1u, &stats), "null text input is rejected");

    ok &= check(pt_system_utf8_validate(utf8_valid, sizeof(utf8_valid), &error_offset), "valid UTF-8 is accepted");
    ok &= check(!pt_system_utf8_validate(utf8_invalid, sizeof(utf8_invalid), &error_offset) && error_offset == 0u,
                "overlong UTF-8 is rejected at its lead byte");
    ok &= check(!pt_system_utf8_validate(utf8_surrogate, sizeof(utf8_surrogate), &error_offset),
                "UTF-8 surrogate encoding is rejected");
    ok &= check(!pt_system_utf8_validate(utf8_truncated, sizeof(utf8_truncated), &error_offset),
                "truncated UTF-8 is rejected");
    ok &= check(!pt_system_utf8_validate(utf8_bad_tail, sizeof(utf8_bad_tail), &error_offset),
                "invalid UTF-8 continuation is rejected");

    ok &= check(pt_system_path_normalize("/var//log/./system.log", path, sizeof(path)) && strcmp(path, "/var/log/system.log") == 0,
                "path normalization collapses separators and dot components");
    ok &= check(pt_system_path_normalize("C:\\Duck\\System\\..\\Logs", path, sizeof(path)) == 0,
                "parent traversal is rejected in Windows paths");
    ok &= check(pt_system_path_normalize("/var/../etc/passwd", path, sizeof(path)) == 0,
                "parent traversal is rejected");
    ok &= check(pt_system_hex_dump((const uint8_t *)"ABC", 3u, dump, sizeof(dump)) && strstr(dump, "41 42 43") != NULL,
                "hex dump emits byte values");
    ok &= check(!pt_system_hex_dump((const uint8_t *)"ABC", 3u, dump, 2u),
                "hex dump rejects an undersized destination");

    if (!ok) return 1;
    puts("Pytyliki system tools v1: all checks passed");
    return 0;
}
