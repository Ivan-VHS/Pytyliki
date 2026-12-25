#include "pytyliki_runtime.h"

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(pytyliki_runtime_value_v1) == 16u,
               "runtime scalar value must match DABI64 DuckValue size");
_Static_assert(offsetof(pytyliki_runtime_value_v1, payload) == 0u,
               "runtime payload offset must match DABI64");
_Static_assert(offsetof(pytyliki_runtime_value_v1, kind) == 8u,
               "runtime kind offset must match DABI64");
_Static_assert(offsetof(pytyliki_runtime_value_v1, flags) == 12u,
               "runtime flags offset must match DABI64");
_Static_assert(sizeof(pytyliki_runtime_context_v1) == 56u,
               "runtime context layout changed without an ABI revision");

static pytyliki_runtime_context_v1 context;

static void reset_context(uint64_t fuel, uint64_t memory, uint64_t depth) {
    assert(pytyliki_runtime_init_v1(&context, fuel, memory, depth) ==
           PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_validate_context_v1(&context) ==
           PYTYLIKI_RUNTIME_OK);
}

static void test_runtime_context_and_budgets(void) {
    reset_context(3u, 128u, 2u);
    assert(pytyliki_runtime_consume_fuel_v1(&context, 2u) ==
           PYTYLIKI_RUNTIME_OK);
    assert(context.fuel_remaining == 1u);
    assert(pytyliki_runtime_consume_fuel_v1(&context, 2u) ==
           PYTYLIKI_RUNTIME_FUEL_EXHAUSTED);
    assert(context.fuel_remaining == 1u);

    assert(pytyliki_runtime_memory_reserve_v1(&context, 96u) ==
           PYTYLIKI_RUNTIME_OK);
    assert(context.memory_live_bytes == 96u);
    assert(pytyliki_runtime_memory_reserve_v1(&context, 33u) ==
           PYTYLIKI_RUNTIME_MEMORY_LIMIT);
    assert(pytyliki_runtime_memory_release_v1(&context, 32u) ==
           PYTYLIKI_RUNTIME_OK);
    assert(context.memory_live_bytes == 64u);
    assert(pytyliki_runtime_memory_release_v1(&context, 65u) ==
           PYTYLIKI_RUNTIME_INVALID_STATE);

    assert(pytyliki_runtime_call_enter_v1(&context) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_call_enter_v1(&context) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_call_enter_v1(&context) ==
           PYTYLIKI_RUNTIME_CALL_DEPTH_LIMIT);
    assert(context.call_depth == 2u);
    assert(pytyliki_runtime_call_leave_v1(&context) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_call_leave_v1(&context) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_call_leave_v1(&context) ==
           PYTYLIKI_RUNTIME_INVALID_STATE);
}

static void test_value_layout_and_validation(void) {
    pytyliki_runtime_value_v1 unit = pytyliki_runtime_value_unit_v1();
    pytyliki_runtime_value_v1 integer =
        pytyliki_runtime_value_i64_v1(INT64_MIN);
    pytyliki_runtime_value_v1 boolean = pytyliki_runtime_value_bool_v1(7);
    pytyliki_runtime_value_v1 invalid = boolean;

    assert(pytyliki_runtime_validate_value_v1(&unit) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_validate_value_v1(&integer) == PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_validate_value_v1(&boolean) == PYTYLIKI_RUNTIME_OK);
    assert(boolean.payload == 1u);
    invalid.payload = 2u;
    assert(pytyliki_runtime_validate_value_v1(&invalid) ==
           PYTYLIKI_RUNTIME_INVALID_VALUE);
    invalid = unit;
    invalid.payload = 1u;
    assert(pytyliki_runtime_validate_value_v1(&invalid) ==
           PYTYLIKI_RUNTIME_INVALID_VALUE);
    invalid = integer;
    invalid.flags = 1u;
    assert(pytyliki_runtime_validate_value_v1(&invalid) ==
           PYTYLIKI_RUNTIME_INVALID_VALUE);
}

static void test_borrowed_byte_view_validation(void) {
    static const uint8_t bytes[] = {1u, 2u, 3u, 4u};
    pytyliki_runtime_bytes_v1 view = {bytes, sizeof(bytes), 0u, 0u};
    assert(pytyliki_runtime_validate_bytes_v1(&view, 4u) ==
           PYTYLIKI_RUNTIME_OK);
    assert(pytyliki_runtime_validate_bytes_v1(&view, 3u) ==
           PYTYLIKI_RUNTIME_INVALID_VIEW);
    view.data = NULL;
    assert(pytyliki_runtime_validate_bytes_v1(&view, 4u) ==
           PYTYLIKI_RUNTIME_OK);
    view.length = 1u;
    assert(pytyliki_runtime_validate_bytes_v1(&view, 4u) ==
           PYTYLIKI_RUNTIME_INVALID_VIEW);
    view.data = bytes;
    view.flags = 1u;
    assert(pytyliki_runtime_validate_bytes_v1(&view, 4u) ==
           PYTYLIKI_RUNTIME_INVALID_VIEW);
}

static void test_signed_arithmetic_and_structured_errors(void) {
    pytyliki_runtime_result_v1 result;
    reset_context(20u, 0u, 1u);

    result = pytyliki_runtime_i64_add_v1(&context, 40, 2);
    assert(result.error.code == PYTYLIKI_RUNTIME_OK);
    assert(result.value.kind == PYTYLIKI_RUNTIME_VALUE_I64);
    assert((int64_t)result.value.payload == 42);

    result = pytyliki_runtime_i64_sub_v1(&context, -5, 7);
    assert(result.error.code == PYTYLIKI_RUNTIME_OK);
    assert((int64_t)result.value.payload == -12);

    result = pytyliki_runtime_i64_mul_v1(&context, -6, 7);
    assert(result.error.code == PYTYLIKI_RUNTIME_OK);
    assert((int64_t)result.value.payload == -42);

    result = pytyliki_runtime_i64_div_v1(&context, -63, 7);
    assert(result.error.code == PYTYLIKI_RUNTIME_OK);
    assert((int64_t)result.value.payload == -9);

    result = pytyliki_runtime_i64_add_v1(&context, INT64_MAX, 1);
    assert(result.error.code == PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW);
    assert(result.value.kind == PYTYLIKI_RUNTIME_VALUE_UNIT);

    result = pytyliki_runtime_i64_sub_v1(&context, INT64_MIN, 1);
    assert(result.error.code == PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW);

    result = pytyliki_runtime_i64_mul_v1(&context, INT64_MIN, -1);
    assert(result.error.code == PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW);

    result = pytyliki_runtime_i64_div_v1(&context, INT64_MIN, -1);
    assert(result.error.code == PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW);

    result = pytyliki_runtime_i64_div_v1(&context, 5, 0);
    assert(result.error.code == PYTYLIKI_RUNTIME_DIVISION_BY_ZERO);

    reset_context(0u, 0u, 1u);
    result = pytyliki_runtime_i64_add_v1(&context, 1, 2);
    assert(result.error.code == PYTYLIKI_RUNTIME_FUEL_EXHAUSTED);
}

static void test_context_rejects_corruption(void) {
    reset_context(1u, 64u, 1u);
    context.struct_size -= 1u;
    assert(pytyliki_runtime_validate_context_v1(&context) ==
           PYTYLIKI_RUNTIME_BAD_ABI);
}

int main(void) {
    test_runtime_context_and_budgets();
    test_value_layout_and_validation();
    test_borrowed_byte_view_validation();
    test_signed_arithmetic_and_structured_errors();
    test_context_rejects_corruption();
    puts("Pytyliki Runtime ABI v1 tests passed");
    return 0;
}
