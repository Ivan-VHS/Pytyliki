#ifndef PYTYLIKI_HEX_DIFF_H
#define PYTYLIKI_HEX_DIFF_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PL_HEX_DIFF_OK = 0,
    PL_HEX_DIFF_INVALID_ARGUMENT = -1,
    PL_HEX_DIFF_IO_ERROR = -2,
    PL_HEX_DIFF_OFFSET_OVERFLOW = -3
};

typedef struct {
    uint64_t differing_bytes;
    uint64_t reported_bytes;
    int truncated;
} pl_hex_diff_result;

/*
 * Compare two already-open binary streams without modifying either input.
 * At most max_rows differences are written to output; the scan itself is not
 * truncated. The result is replaced only after a complete successful scan.
 */
int pl_hex_diff_stream(FILE *left, FILE *right, FILE *output,
                       uint64_t max_rows, pl_hex_diff_result *result);

#ifdef __cplusplus
}
#endif

#endif
