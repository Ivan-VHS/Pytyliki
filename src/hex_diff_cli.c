#include "hex_diff.h"

#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_MAX_ROWS UINT64_C(64)
#define MAX_ALLOWED_ROWS UINT64_C(10000)

static int parse_limit(const char *text, uint64_t *value)
{
    char *end = NULL;
    unsigned long long parsed;

    if (text == NULL || text[0] == '\0' || value == NULL) return -1;
    errno = 0;
    parsed = strtoull(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' ||
        parsed > (unsigned long long)MAX_ALLOWED_ROWS) {
        return -1;
    }

    *value = (uint64_t)parsed;
    return 0;
}

static void usage(FILE *output)
{
    fputs("Pytyliki hex-diff — read-only binary comparison\n"
          "Usage:\n"
          "  pytyliki-hex-diff LEFT RIGHT [--max-rows N]\n"
          "  pytyliki-hex-diff --help\n"
          "\n"
          "N is the maximum number of differing offsets printed (0..10000).\n"
          "The complete inputs are scanned even when the output is capped.\n"
          "Exit codes: 0 identical, 1 different, 2 invalid input or I/O error.\n",
          output);
}

int main(int argc, char **argv)
{
    const char *left_path;
    const char *right_path;
    uint64_t max_rows = DEFAULT_MAX_ROWS;
    FILE *left = NULL;
    FILE *right = NULL;
    pl_hex_diff_result result = {0u, 0u, 0};
    int status;

    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        usage(stdout);
        return 0;
    }
    if (argc != 3 && argc != 5) {
        usage(stderr);
        return 2;
    }
    if (argc == 5) {
        if (strcmp(argv[3], "--max-rows") != 0 ||
            parse_limit(argv[4], &max_rows) != 0) {
            usage(stderr);
            return 2;
        }
    }

    left_path = argv[1];
    right_path = argv[2];
    left = fopen(left_path, "rb");
    if (left == NULL) {
        fprintf(stderr, "hex-diff: cannot open left input: %s\n", left_path);
        return 2;
    }

    right = fopen(right_path, "rb");
    if (right == NULL) {
        fprintf(stderr, "hex-diff: cannot open right input: %s\n", right_path);
        (void)fclose(left);
        return 2;
    }

    status = pl_hex_diff_stream(left, right, stdout, max_rows, &result);
    if (fclose(left) != 0 && status == PL_HEX_DIFF_OK) status = PL_HEX_DIFF_IO_ERROR;
    if (fclose(right) != 0 && status == PL_HEX_DIFF_OK) status = PL_HEX_DIFF_IO_ERROR;

    if (status != PL_HEX_DIFF_OK) {
        fprintf(stderr, "hex-diff: comparison failed (%d)\n", status);
        return 2;
    }

    printf("Differing bytes: %" PRIu64 " | rows printed: %" PRIu64
           " | output truncated: %s\n",
           result.differing_bytes, result.reported_bytes,
           result.truncated ? "yes" : "no");
    return result.differing_bytes == 0u ? 0 : 1;
}
