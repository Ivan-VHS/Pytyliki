#include "pytyliki_runtime.h"

#include <limits.h>
#include <string.h>

static pytyliki_runtime_result_v1 make_result(
    pytyliki_runtime_status_v1 status,
    int64_t value,
    uint64_t detail) {
    pytyliki_runtime_result_v1 result;
    memset(&result, 0, sizeof(result));
    result.value.kind = (uint32_t)PYTYLIKI_RUNTIME_VALUE_UNIT;
    if (status == PYTYLIKI_RUNTIME_OK) {
        result.value.payload = (uint64_t)value;
        result.value.kind = (uint32_t)PYTYLIKI_RUNTIME_VALUE_I64;
    } else {
        result.error.code = (uint32_t)status;
        result.error.detail = detail;
    }
    return result;
}

pytyliki_runtime_status_v1 pytyliki_runtime_validate_context_v1(
    const pytyliki_runtime_context_v1 *context) {
    if (context == NULL) return PYTYLIKI_RUNTIME_INVALID_ARGUMENT;
    if (context->struct_size != (uint32_t)sizeof(*context) ||
        context->abi_version != PYTYLIKI_RUNTIME_ABI_V1 ||
        context->flags != 0u || context->reserved != 0u) {
        return PYTYLIKI_RUNTIME_BAD_ABI;
    }
    if (context->memory_live_bytes > context->memory_limit_bytes ||
        context->call_depth > context->max_call_depth) {
        return PYTYLIKI_RUNTIME_INVALID_STATE;
    }
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_init_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t fuel_budget,
    uint64_t memory_limit_bytes,
    uint64_t maximum_call_depth) {
    if (context == NULL || maximum_call_depth == 0u)
        return PYTYLIKI_RUNTIME_INVALID_ARGUMENT;
    memset(context, 0, sizeof(*context));
    context->struct_size = (uint32_t)sizeof(*context);
    context->abi_version = PYTYLIKI_RUNTIME_ABI_V1;
    context->fuel_remaining = fuel_budget;
    context->memory_limit_bytes = memory_limit_bytes;
    context->max_call_depth = maximum_call_depth;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_consume_fuel_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t units) {
    pytyliki_runtime_status_v1 status =
        pytyliki_runtime_validate_context_v1(context);
    if (status != PYTYLIKI_RUNTIME_OK) return status;
    if (units > context->fuel_remaining)
        return PYTYLIKI_RUNTIME_FUEL_EXHAUSTED;
    context->fuel_remaining -= units;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_memory_reserve_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t bytes) {
    pytyliki_runtime_status_v1 status =
        pytyliki_runtime_validate_context_v1(context);
    if (status != PYTYLIKI_RUNTIME_OK) return status;
    if (bytes > context->memory_limit_bytes - context->memory_live_bytes)
        return PYTYLIKI_RUNTIME_MEMORY_LIMIT;
    context->memory_live_bytes += bytes;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_memory_release_v1(
    pytyliki_runtime_context_v1 *context,
    uint64_t bytes) {
    pytyliki_runtime_status_v1 status =
        pytyliki_runtime_validate_context_v1(context);
    if (status != PYTYLIKI_RUNTIME_OK) return status;
    if (bytes > context->memory_live_bytes)
        return PYTYLIKI_RUNTIME_INVALID_STATE;
    context->memory_live_bytes -= bytes;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_call_enter_v1(
    pytyliki_runtime_context_v1 *context) {
    pytyliki_runtime_status_v1 status =
        pytyliki_runtime_validate_context_v1(context);
    if (status != PYTYLIKI_RUNTIME_OK) return status;
    if (context->call_depth >= context->max_call_depth)
        return PYTYLIKI_RUNTIME_CALL_DEPTH_LIMIT;
    ++context->call_depth;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_status_v1 pytyliki_runtime_call_leave_v1(
    pytyliki_runtime_context_v1 *context) {
    pytyliki_runtime_status_v1 status =
        pytyliki_runtime_validate_context_v1(context);
    if (status != PYTYLIKI_RUNTIME_OK) return status;
    if (context->call_depth == 0u)
        return PYTYLIKI_RUNTIME_INVALID_STATE;
    --context->call_depth;
    return PYTYLIKI_RUNTIME_OK;
}

pytyliki_runtime_value_v1 pytyliki_runtime_value_unit_v1(void) {
    pytyliki_runtime_value_v1 value = {0u, (uint32_t)PYTYLIKI_RUNTIME_VALUE_UNIT, 0u};
    return value;
}

pytyliki_runtime_value_v1 pytyliki_runtime_value_i64_v1(int64_t input) {
    pytyliki_runtime_value_v1 value = {
        (uint64_t)input, (uint32_t)PYTYLIKI_RUNTIME_VALUE_I64, 0u
    };
    return value;
}

pytyliki_runtime_value_v1 pytyliki_runtime_value_bool_v1(int input) {
    pytyliki_runtime_value_v1 value = {
        input != 0 ? UINT64_C(1) : UINT64_C(0),
        (uint32_t)PYTYLIKI_RUNTIME_VALUE_BOOL,
        0u
    };
    return value;
}

pytyliki_runtime_status_v1 pytyliki_runtime_validate_value_v1(
    const pytyliki_runtime_value_v1 *value) {
    if (value == NULL) return PYTYLIKI_RUNTIME_INVALID_ARGUMENT;
    if (value->flags != 0u) return PYTYLIKI_RUNTIME_INVALID_VALUE;
    switch ((pytyliki_runtime_value_kind_v1)value->kind) {
        case PYTYLIKI_RUNTIME_VALUE_UNIT:
            return value->payload == 0u
                ? PYTYLIKI_RUNTIME_OK : PYTYLIKI_RUNTIME_INVALID_VALUE;
        case PYTYLIKI_RUNTIME_VALUE_I64:
            return PYTYLIKI_RUNTIME_OK;
        case PYTYLIKI_RUNTIME_VALUE_BOOL:
            return value->payload <= UINT64_C(1)
                ? PYTYLIKI_RUNTIME_OK : PYTYLIKI_RUNTIME_INVALID_VALUE;
        default:
            return PYTYLIKI_RUNTIME_INVALID_VALUE;
    }
}

pytyliki_runtime_status_v1 pytyliki_runtime_validate_bytes_v1(
    const pytyliki_runtime_bytes_v1 *view,
    uint64_t maximum_length) {
    uintptr_t address;
    if (view == NULL) return PYTYLIKI_RUNTIME_INVALID_ARGUMENT;
    if (view->flags != 0u || view->reserved != 0u ||
        view->length > maximum_length) {
        return PYTYLIKI_RUNTIME_INVALID_VIEW;
    }
    if (view->length == 0u) return PYTYLIKI_RUNTIME_OK;
    if (view->data == NULL) return PYTYLIKI_RUNTIME_INVALID_VIEW;
    address = (uintptr_t)view->data;
    if (view->length > (uint64_t)(UINTPTR_MAX - address))
        return PYTYLIKI_RUNTIME_INVALID_VIEW;
    return PYTYLIKI_RUNTIME_OK;
}

static pytyliki_runtime_status_v1 consume_one(
    pytyliki_runtime_context_v1 *context) {
    return pytyliki_runtime_consume_fuel_v1(context, UINT64_C(1));
}

pytyliki_runtime_result_v1 pytyliki_runtime_i64_add_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right) {
    pytyliki_runtime_status_v1 status = consume_one(context);
    if (status != PYTYLIKI_RUNTIME_OK) return make_result(status, 0, 0u);
    if ((right > 0 && left > INT64_MAX - right) ||
        (right < 0 && left < INT64_MIN - right))
        return make_result(PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW, 0, 0u);
    return make_result(PYTYLIKI_RUNTIME_OK, left + right, 0u);
}

pytyliki_runtime_result_v1 pytyliki_runtime_i64_sub_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right) {
    pytyliki_runtime_status_v1 status = consume_one(context);
    if (status != PYTYLIKI_RUNTIME_OK) return make_result(status, 0, 0u);
    if ((right < 0 && left > INT64_MAX + right) ||
        (right > 0 && left < INT64_MIN + right))
        return make_result(PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW, 0, 0u);
    return make_result(PYTYLIKI_RUNTIME_OK, left - right, 0u);
}

pytyliki_runtime_result_v1 pytyliki_runtime_i64_mul_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right) {
    pytyliki_runtime_status_v1 status = consume_one(context);
    if (status != PYTYLIKI_RUNTIME_OK) return make_result(status, 0, 0u);
    if (left != 0 && right != 0) {
        int overflow = 0;
        if (left > 0) {
            overflow = right > 0
                ? left > INT64_MAX / right
                : right < INT64_MIN / left;
        } else {
            overflow = right > 0
                ? left < INT64_MIN / right
                : right < INT64_MAX / left;
        }
        if (overflow)
            return make_result(PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW, 0, 0u);
    }
    return make_result(PYTYLIKI_RUNTIME_OK, left * right, 0u);
}

pytyliki_runtime_result_v1 pytyliki_runtime_i64_div_v1(
    pytyliki_runtime_context_v1 *context, int64_t left, int64_t right) {
    pytyliki_runtime_status_v1 status = consume_one(context);
    if (status != PYTYLIKI_RUNTIME_OK) return make_result(status, 0, 0u);
    if (right == 0)
        return make_result(PYTYLIKI_RUNTIME_DIVISION_BY_ZERO, 0, 0u);
    if (left == INT64_MIN && right == -1)
        return make_result(PYTYLIKI_RUNTIME_ARITHMETIC_OVERFLOW, 0, 0u);
    return make_result(PYTYLIKI_RUNTIME_OK, left / right, 0u);
}

const char *pytyliki_runtime_status_name_v1(
    pytyliki_runtime_status_v1 status) {
    static const char *const names[] = {
        "ok", "invalid argument", "bad runtime ABI", "invalid runtime state",
        "fuel exhausted", "memory limit exceeded", "call depth limit exceeded",
        "invalid runtime value", "invalid borrowed byte view",
        "arithmetic overflow", "division by zero"
    };
    return (unsigned)status < sizeof(names) / sizeof(names[0])
        ? names[(unsigned)status] : "unknown runtime status";
}
