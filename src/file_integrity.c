#include "file_integrity.h"

#include <inttypes.h>
#include <limits.h>
#include <stddef.h>

#define PL_FILE_COMPARE_CHUNK_SIZE 4096u

static int write_difference(FILE *output, uint64_t offset,
                            int left_has_byte, unsigned char left_byte,
                            int right_has_byte, unsigned char right_byte)
{
    int written;

    if (left_has_byte && right_has_byte) {
        written = fprintf(output, "0x%016" PRIx64 "  %02X -> %02X\n",
                          offset, (unsigned)left_byte, (unsigned)right_byte);
    } else if (left_has_byte) {
        written = fprintf(output, "0x%016" PRIx64 "  %02X -> EOF\n",
                          offset, (unsigned)left_byte);
    } else {
        written = fprintf(output, "0x%016" PRIx64 "  EOF -> %02X\n",
                          offset, (unsigned)right_byte);
    }

    return written < 0 || ferror(output) ? PL_FILE_COMPARE_IO_ERROR : PL_FILE_COMPARE_OK;
}

static int read_chunk(FILE *input, unsigned char *buffer,
                      size_t capacity, size_t *read_count)
{
    size_t total = 0u;

    if (input == NULL || buffer == NULL || read_count == NULL) {
        return PL_FILE_COMPARE_INVALID_ARGUMENT;
    }

    while (total < capacity) {
        const size_t amount = fread(buffer + total, 1u, capacity - total, input);
        total += amount;

        if (ferror(input)) return PL_FILE_COMPARE_IO_ERROR;
        if (feof(input)) break;
        if (amount == 0u) return PL_FILE_COMPARE_IO_ERROR;
    }

    *read_count = total;
    return PL_FILE_COMPARE_OK;
}

int pl_file_compare_stream(FILE *left, FILE *right, FILE *output,
                       uint64_t max_rows, pl_file_compare_result *result)
{
    unsigned char left_buffer[PL_FILE_COMPARE_CHUNK_SIZE];
    unsigned char right_buffer[PL_FILE_COMPARE_CHUNK_SIZE];
    pl_file_compare_result next = {0u, 0u, 0};
    uint64_t offset = 0u;

    if (left == NULL || right == NULL || output == NULL || result == NULL) {
        return PL_FILE_COMPARE_INVALID_ARGUMENT;
    }

    for (;;) {
        size_t left_count = 0u;
        size_t right_count = 0u;
        size_t span;
        size_t index;

        if (read_chunk(left, left_buffer, sizeof left_buffer, &left_count) != PL_FILE_COMPARE_OK ||
            read_chunk(right, right_buffer, sizeof right_buffer, &right_count) != PL_FILE_COMPARE_OK) {
            return PL_FILE_COMPARE_IO_ERROR;
        }
        span = left_count > right_count ? left_count : right_count;
        if (span == 0u) break;

        for (index = 0u; index < span; ++index) {
            const int left_has_byte = index < left_count;
            const int right_has_byte = index < right_count;
            const unsigned char left_byte = left_has_byte ? left_buffer[index] : 0u;
            const unsigned char right_byte = right_has_byte ? right_buffer[index] : 0u;
            const int differs = !left_has_byte || !right_has_byte ||
                                left_byte != right_byte;

            if (differs) {
                if (next.differing_bytes == UINT64_MAX) {
                    return PL_FILE_COMPARE_OFFSET_OVERFLOW;
                }
                ++next.differing_bytes;

                if (next.reported_bytes < max_rows) {
                    const int status = write_difference(
                        output, offset, left_has_byte, left_byte,
                        right_has_byte, right_byte);
                    if (status != PL_FILE_COMPARE_OK) return status;
                    ++next.reported_bytes;
                }
            }

            if (offset == UINT64_MAX) return PL_FILE_COMPARE_OFFSET_OVERFLOW;
            ++offset;
        }
    }

    next.truncated = next.differing_bytes > next.reported_bytes;
    *result = next;
    return PL_FILE_COMPARE_OK;
}
