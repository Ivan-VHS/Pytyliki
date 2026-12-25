#ifndef PYTYLIKI_RUNTIME_H
#define PYTYLIKI_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_RUNTIME_ABI_V1 UINT32_C(1)

typedef enum pytyliki_runtime_status_v1 {
    PYTYLIKI_RUNTIME_OK = 0,
    PYTYLIKI_RUNTIME_INVALID_ARGUMENT = 1,
    PYTYLIKI_RUNTIME_BAD_ABI = 2,
    PYTYLIKI_RUNTIME_INVALID_STATE = 3,
    PYTYLIKI_RUNTIME_FUEL_EXHAUSTED = 4,
    PYTYLIKI_RUNTIME_MEMORY_LIMIT = 5,
    PYTYLIKI_RUNTIME_CALL_DEPTH_LIMIT = 6,
    PYTYLIKI_RUNTIME_INVALID_VALUE = 7,
    PYTYLIKI_RUNTIME_INVALID_VIEW = 8,
    PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW = 9,
    PYTYLIKI_RUNTIME_DIVISION_BY_ZERO = 10
} pytyliki_runtime_status_v1;

/* Scalar tags intentionally match the implemented DABI64 v1 tags. */
typedef enum pytyliki_runtime_value_kind_v1 {
    PYTYLIKI_RUNTIME_VALUE_UNIT = 0,
    PYTYLIKI_RUNTIME_VALUE_I64 = 1,
    PYTYLIKI_RUNTIME_VALUE_BOOL = 2
} pytyliki_runtime_value_kind_v1;

typedef struct pytyliki_runtime_value_v1 {
    uint64_t payload;
    uint32_t kind;
    uint32_t flags;
} pytyliki_runtime_value_v1;

typedef struct pytyliki_runtime_error_v1 {
    uint32_t code;
    uint32_t reserved;
    uint64_t detail;
} pytyliki_runtime_error_v1;

typedef struct pytyliki_runtime_result_v1 {
    pytyliki_runtime_value_v1 value;
    pytyliki_runtime_error_v1 error;
} pytyliki_runtime_result_v1;

/* Borrowed, non-owning view. The runtime never retains or frees data. */
typedef struct pytyliki_runtime_bytes_v1 {
    const uint8_t *data;
    uint64_t length;
    uint32_t flags;
    uint32_t reserved;
} pytyliki_runtime_bytes_v1;

/* Accounting and execution limits; this context does not grant host effects. */
typedef struct pytyliki_runtime_context_v1 {
    uint32_t struct_size;
    uint32_t abi_version;
    uint32_t flags;
    uint32_t reserved;
    uint64_t fuel_remaining;
    uint64_t memory_limit_bytes;
    uint64_t memory_live_bytes;
    uint64_t call_depth;
    uint64_t max_call_depth;
} pytyliki_runtime_context_v1;

pytyliki_runtime_status_v1 pytyliki_runtime_init_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t fuel_budget,
    uint64_t memory_limit_bytes,
    uint64_t maximum_call_depth);

pytyliki_runtime_status_v1 pytyliki_runtime_validate_context_v1(
    const pytyliki_runtime_context_v1 *context);

pytyliki_runtime_status_v1 pytyliki_runtime_consume_fuel_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t units);

pytyliki_runtime_status_v1 pytyliki_runtime_memory_reserve_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t bytes);

pytyliki_runtime_status_v1 pytyliki_runtime_memory_release_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t bytes);

pytyliki_runtime_status_v1 pytyliki_runtime_call_enter_v1(
    pytyliki_runtime_context_v1 *context);

pytyliki_runtime_status_v1 pytyliki_runtime_call_leave_v1(
    pytyliki_runtime_context_v1 *context);

pytyliki_runtime_value_v1 pytyliki_runtime_value_unit_v1(void);
pytyliki_runtime_value_v1 pytyliki_runtime_value_i64_v1(int64_t value);
pytyliki_runtime_value_v1 pytyliki_runtime_value_bool_v1(int value);

pytyliki_runtime_status_v1 pytyliki_runtime_validate_value_v1(
    const pytyliki_runtime_value_v1 *value);

pytyliki_runtime_status_v1 pytyliki_runtime_validate_bytes_v1(
    const pytyliki_runtime_bytes_v1 *view,
    uint64_t maximum_length);

pytyliki_runtime_result_v1 pytyliki_runtime_i64_add_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right);

pytyliki_runtime_result_v1 pytyliki_runtime_i64_sub_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right);

pytyliki_runtime_result_v1 pytyliki_runtime_i64_mul_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right);

pytyliki_runtime_result_v1 pytyliki_runtime_i64_div_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right);

const char *pytyliki_runtime_status_name_v1(
    pytyliki_runtime_status_v1 status);

#ifdef __cplusplus
}
#endif

#endif
