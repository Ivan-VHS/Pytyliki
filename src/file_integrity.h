#ifndef PYTYLIKI_FILE_INTEGRITY_H
#define PYTYLIKI_FILE_INTEGRITY_H

#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PL_FILE_COMPARE_OK = 0,
    PL_FILE_COMPARE_INVALID_ARGUMENT = -1,
    PL_FILE_COMPARE_IO_ERROR = -2,
    PL_FILE_COMPARE_OFFSET_OVERFLOW = -3
};

typedef struct {
    uint64_t differing_bytes;
    uint64_t reported_bytes;
    int truncated;
} pl_file_compare_result;

/*
 * Compare two already-open binary streams without modifying either input.
 * At most max_rows differences are written to output; the scan itself is not
 * truncated. The result is replaced only after a complete successful scan.
 */
int pl_file_compare_stream(FILE *left, FILE *right, FILE *output,
                       uint64_t max_rows, pl_file_compare_result *result);

#ifdef __cplusplus
}
#endif

#endif
