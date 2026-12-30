#ifndef PYTYLIKI_TEST_DABI64_ABI_H
#define PYTYLIKI_TEST_DABI64_ABI_H

#include <stddef.h>
#include <stdint.h>

/*
 * Test-only mirror of the DAK public contract:
 * Ivan-VHS/DAK/include/duckos/abi/dabi64.h.
 * The cross-repository workflow checks these offsets against that header.
 */
#define TEST_DABI64_MAGIC UINT32_C(0x49424144)
#define TEST_DABI64_MAJOR 1u
#define TEST_DABI64_MINOR 0u

enum {
    TEST_DUCK_VALUE_UNIT = 0u,
    TEST_DUCK_VALUE_I64 = 1u
};

typedef struct test_duck_value {
    uint64_t payload;
    uint32_t kind;
    uint32_t flags;
} test_duck_value;

typedef struct test_duck_call_frame {
    uint32_t magic;
    uint16_t abi_major;
    uint16_t abi_minor;
    uint32_t byte_size;
    uint32_t argument_count;
    uint32_t capture_count;
    uint32_t flags;
    uint32_t reserved0;
    uint32_t reserved1;
    const test_duck_value *arguments;
    const test_duck_value *captures;
} test_duck_call_frame;

typedef struct test_duck_call_result {
    test_duck_value value;
} test_duck_call_result;

enum {
    TEST_DUCK_STATUS_OK = 0u,
    TEST_DUCK_STATUS_INVALID_POINTER = 1u,
    TEST_DUCK_STATUS_BAD_MAGIC = 2u,
    TEST_DUCK_STATUS_VERSION_MISMATCH = 3u,
    TEST_DUCK_STATUS_BAD_FRAME_SIZE = 4u,
    TEST_DUCK_STATUS_BAD_ALIGNMENT = 5u,
    TEST_DUCK_STATUS_INVALID_FLAGS = 7u,
    TEST_DUCK_STATUS_ARITHMETIC_OVERFLOW = 16u,
    TEST_DUCK_STATUS_DIVISION_BY_ZERO = 17u,
    TEST_DUCK_STATUS_BAD_ARGUMENT_LAYOUT = 18u
};

_Static_assert(sizeof(test_duck_value) == 16u, "DABI64 value layout mismatch");
_Static_assert(offsetof(test_duck_value, payload) == 0u, "DABI64 payload offset mismatch");
_Static_assert(offsetof(test_duck_value, kind) == 8u, "DABI64 kind offset mismatch");
_Static_assert(offsetof(test_duck_value, flags) == 12u, "DABI64 flags offset mismatch");
_Static_assert(sizeof(test_duck_call_frame) == 48u, "DABI64 frame layout mismatch");
_Static_assert(offsetof(test_duck_call_frame, arguments) == 32u, "DABI64 args offset mismatch");
_Static_assert(offsetof(test_duck_call_frame, captures) == 40u, "DABI64 captures offset mismatch");
_Static_assert(sizeof(test_duck_call_result) == 16u, "DABI64 result layout mismatch");

#endif
