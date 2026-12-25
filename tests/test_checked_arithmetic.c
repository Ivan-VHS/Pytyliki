#include <pytyliki/checked.h>

#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdint.h>
#include <string.h>

static void test_checked_add(void) {
    uint64_t value = 77u;

    assert(pl_checked_add_u64(0u, 0u, &value) == PL_CHECKED_OK);
    assert(value == 0u);
    assert(pl_checked_add_u64(UINT64_MAX - 1u, 1u, &value) == PL_CHECKED_OK);
    assert(value == UINT64_MAX);
    value = 77u;
    assert(pl_checked_add_u64(UINT64_MAX, 1u, &value) == PL_CHECKED_OVERFLOW);
    assert(value == 77u);
    assert(pl_checked_add_u64(1u, 2u, NULL) == PL_CHECKED_INVALID_ARGUMENT);
}

static void test_checked_subtract(void) {
    uint64_t value = 77u;

    assert(pl_checked_sub_u64(9u, 4u, &value) == PL_CHECKED_OK);
    assert(value == 5u);
    value = 77u;
    assert(pl_checked_sub_u64(0u, 1u, &value) == PL_CHECKED_OVERFLOW);
    assert(value == 77u);
}

static void test_checked_multiply(void) {
    uint64_t value = 77u;

    assert(pl_checked_mul_u64(0u, UINT64_MAX, &value) == PL_CHECKED_OK);
    assert(value == 0u);
    assert(pl_checked_mul_u64(UINT64_MAX, 1u, &value) == PL_CHECKED_OK);
    assert(value == UINT64_MAX);
    value = 77u;
    assert(pl_checked_mul_u64(UINT64_MAX, 2u, &value) == PL_CHECKED_OVERFLOW);
    assert(value == 77u);
}

static void test_checked_divide(void) {
    uint64_t value = 77u;

    assert(pl_checked_div_u64(UINT64_MAX, 3u, &value) == PL_CHECKED_OK);
    assert(value == UINT64_MAX / 3u);
    value = 77u;
    assert(pl_checked_div_u64(4u, 0u, &value) == PL_CHECKED_DIVIDE_BY_ZERO);
    assert(value == 77u);
    assert(pl_checked_div_u64(4u, 2u, NULL) == PL_CHECKED_INVALID_ARGUMENT);
}

static void test_wrapping_policies(void) {
    assert(pl_wrapping_add_u64(UINT64_MAX, 1u) == 0u);
    assert(pl_wrapping_sub_u64(0u, 1u) == UINT64_MAX);
    assert(pl_wrapping_mul_u64(UINT64_MAX, 2u) == UINT64_MAX - 1u);
}

static void test_saturating_policies(void) {
    assert(pl_saturating_add_u64(UINT64_MAX, 1u) == UINT64_MAX);
    assert(pl_saturating_sub_u64(0u, 1u) == 0u);
    assert(pl_saturating_mul_u64(UINT64_MAX, 2u) == UINT64_MAX);
    assert(pl_saturating_add_u64(10u, 20u) == 30u);
}

static void test_status_text(void) {
    assert(strcmp(pl_checked_status_string(PL_CHECKED_OK), "success") == 0);
    assert(strcmp(pl_checked_status_string(PL_CHECKED_OVERFLOW),
                  "unsigned arithmetic overflow") == 0);
    assert(strcmp(pl_checked_status_string(PL_CHECKED_DIVIDE_BY_ZERO),
                  "division by zero") == 0);
}

int main(void) {
    test_checked_add();
    test_checked_subtract();
    test_checked_multiply();
    test_checked_divide();
    test_wrapping_policies();
    test_saturating_policies();
    test_status_text();
    return 0;
}
