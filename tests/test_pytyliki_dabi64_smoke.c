#include "support/dabi64_test_abi.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef uint64_t (*dabi64_bridge)(
    const test_duck_call_frame *frame,
    test_duck_call_result *result);

extern uint64_t pytyliki_test_call_add(
    const test_duck_call_frame *, test_duck_call_result *);
extern uint64_t pytyliki_test_call_subtract(
    const test_duck_call_frame *, test_duck_call_result *);
extern uint64_t pytyliki_test_call_multiply(
    const test_duck_call_frame *, test_duck_call_result *);
extern uint64_t pytyliki_test_call_divide(
    const test_duck_call_frame *, test_duck_call_result *);
extern uint64_t pytyliki_test_call_add_then_subtract(
    const test_duck_call_frame *, test_duck_call_result *);

static void prepare_frame(test_duck_call_frame *frame,
                          test_duck_value arguments[2],
                          int64_t left, int64_t right) {
    memset(frame, 0, sizeof(*frame));
    arguments[0].payload = (uint64_t)left;
    arguments[0].kind = TEST_DUCK_VALUE_I64;
    arguments[0].flags = 0u;
    arguments[1].payload = (uint64_t)right;
    arguments[1].kind = TEST_DUCK_VALUE_I64;
    arguments[1].flags = 0u;
    frame->magic = TEST_DABI64_MAGIC;
    frame->abi_major = TEST_DABI64_MAJOR;
    frame->abi_minor = TEST_DABI64_MINOR;
    frame->byte_size = (uint32_t)sizeof(*frame);
    frame->argument_count = 2u;
    frame->arguments = arguments;
}

static void assert_success(dabi64_bridge call, int64_t left, int64_t right,
                           int64_t expected) {
    _Alignas(16) test_duck_value arguments[2];
    _Alignas(16) test_duck_call_frame frame;
    _Alignas(16) test_duck_call_result result;
    prepare_frame(&frame, arguments, left, right);
    memset(&result, 0xA5, sizeof(result));
    assert(call(&frame, &result) == TEST_DUCK_STATUS_OK);
    assert(result.value.kind == TEST_DUCK_VALUE_I64);
    assert(result.value.flags == 0u);
    assert((int64_t)result.value.payload == expected);
}

static void assert_error_unchanged(dabi64_bridge call,
                                   test_duck_call_frame *frame,
                                   test_duck_call_result *result,
                                   uint64_t expected_status) {
    const test_duck_call_result before = *result;
    assert(call(frame, result) == expected_status);
    assert(memcmp(result, &before, sizeof(before)) == 0);
}

int main(void) {
    _Alignas(16) test_duck_value arguments[2];
    _Alignas(16) test_duck_call_frame frame;
    _Alignas(16) test_duck_call_result result;

    assert_success(pytyliki_test_call_add, 41, 1, 42);
    assert_success(pytyliki_test_call_subtract, 7, 9, -2);
    assert_success(pytyliki_test_call_multiply, -6, 7, -42);
    assert_success(pytyliki_test_call_divide, -63, 7, -9);
    assert_success(pytyliki_test_call_add_then_subtract, 30, 17, 30);

    prepare_frame(&frame, arguments, INT64_MAX, 1);
    result.value.payload = UINT64_C(0x123456789abcdef0);
    result.value.kind = TEST_DUCK_VALUE_UNIT;
    result.value.flags = 7u;
    assert_error_unchanged(pytyliki_test_call_add, &frame, &result,
                           TEST_DUCK_STATUS_ARITHMETIC_OVERFLOW);

    prepare_frame(&frame, arguments, 9, 0);
    assert_error_unchanged(pytyliki_test_call_divide, &frame, &result,
                           TEST_DUCK_STATUS_DIVISION_BY_ZERO);

    prepare_frame(&frame, arguments, 1, 2);
    frame.magic = 0u;
    assert_error_unchanged(pytyliki_test_call_add, &frame, &result,
                           TEST_DUCK_STATUS_BAD_MAGIC);

    prepare_frame(&frame, arguments, 1, 2);
    arguments[1].kind = TEST_DUCK_VALUE_UNIT;
    assert_error_unchanged(pytyliki_test_call_add, &frame, &result,
                           TEST_DUCK_STATUS_BAD_ARGUMENT_LAYOUT);

    prepare_frame(&frame, arguments, 1, 2);
    frame.flags = 1u;
    assert_error_unchanged(pytyliki_test_call_add, &frame, &result,
                           TEST_DUCK_STATUS_INVALID_FLAGS);

    prepare_frame(&frame, arguments, 1, 2);
    frame.argument_count = 1u;
    assert_error_unchanged(pytyliki_test_call_add, &frame, &result,
                           TEST_DUCK_STATUS_BAD_ARGUMENT_LAYOUT);

    prepare_frame(&frame, arguments, 1, 2);
    assert(pytyliki_test_call_add(NULL, &result) ==
           TEST_DUCK_STATUS_INVALID_POINTER);
    assert(pytyliki_test_call_add(&frame, NULL) ==
           TEST_DUCK_STATUS_INVALID_POINTER);

    puts("Pytyliki x86_64 DABI64 generated-code smoke tests passed");
    return 0;
}
