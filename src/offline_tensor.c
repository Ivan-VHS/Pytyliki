#include "offline_tensor.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

static int checked_multiply_size(size_t left, size_t right, size_t *result)
{
    if (result == NULL || (right != 0u && left > SIZE_MAX / right)) {
        return 0;
    }
    *result = left * right;
    return 1;
}

static int tensor_span(size_t rows, size_t columns, size_t stride, size_t *span)
{
    size_t prefix = 0u;
    if (span == NULL || rows == 0u || columns == 0u || stride < columns ||
        !checked_multiply_size(rows - 1u, stride, &prefix) ||
        prefix > SIZE_MAX - columns) {
        return 0;
    }
    *span = prefix + columns;
    return *span <= (size_t)PL_OFFLINE_TENSOR_MAX_ELEMENTS;
}

static int ranges_overlap(const void *left, size_t left_bytes,
                          const void *right, size_t right_bytes)
{
    const uintptr_t left_start = (uintptr_t)left;
    const uintptr_t right_start = (uintptr_t)right;
    uintptr_t left_end = 0u;
    uintptr_t right_end = 0u;

    if (left_bytes > UINTPTR_MAX - left_start ||
        right_bytes > UINTPTR_MAX - right_start) {
        return 1;
    }
    left_end = left_start + left_bytes;
    right_end = right_start + right_bytes;
    return left_start < right_end && right_start < left_end;
}

static int values_are_finite(const pl_offline_tensor_const_f32 tensor)
{
    size_t row = 0u;
    size_t column = 0u;
    for (row = 0u; row < tensor.rows; ++row) {
        for (column = 0u; column < tensor.columns; ++column) {
            const float value = tensor.data[row * tensor.stride + column];
            if (!isfinite(value) || fabsf(value) > 1000000.0F) {
                return 0;
            }
        }
    }
    return 1;
}

pl_offline_tensor_status pl_offline_tensor_matmul_f32(
    pl_offline_tensor_const_f32 left,
    pl_offline_tensor_const_f32 right,
    pl_offline_tensor_f32 output)
{
    size_t left_span = 0u;
    size_t right_span = 0u;
    size_t output_span = 0u;
    size_t left_bytes = 0u;
    size_t right_bytes = 0u;
    size_t output_bytes = 0u;
    size_t row_block = 0u;
    size_t column_block = 0u;
    size_t inner_block = 0u;

    if (left.data == NULL || right.data == NULL || output.data == NULL ||
        !tensor_span(left.rows, left.columns, left.stride, &left_span) ||
        !tensor_span(right.rows, right.columns, right.stride, &right_span) ||
        !tensor_span(output.rows, output.columns, output.stride, &output_span)) {
        return PL_OFFLINE_TENSOR_INVALID_ARGUMENT;
    }

    if (left.columns != right.rows || output.rows != left.rows ||
        output.columns != right.columns) {
        return PL_OFFLINE_TENSOR_INVALID_SHAPE;
    }

    if (!checked_multiply_size(left_span, sizeof(float), &left_bytes) ||
        !checked_multiply_size(right_span, sizeof(float), &right_bytes) ||
        !checked_multiply_size(output_span, sizeof(float), &output_bytes)) {
        return PL_OFFLINE_TENSOR_CAPACITY;
    }

    if (ranges_overlap(left.data, left_bytes, output.data, output_bytes) ||
        ranges_overlap(right.data, right_bytes, output.data, output_bytes)) {
        return PL_OFFLINE_TENSOR_INVALID_ARGUMENT;
    }

    if (!values_are_finite(left) || !values_are_finite(right)) {
        return PL_OFFLINE_TENSOR_NUMERIC_RANGE;
    }

    for (row_block = 0u; row_block < output.rows; row_block += PL_OFFLINE_TENSOR_TILE) {
        const size_t row_end = row_block + PL_OFFLINE_TENSOR_TILE < output.rows
            ? row_block + PL_OFFLINE_TENSOR_TILE : output.rows;
        for (column_block = 0u; column_block < output.columns;
             column_block += PL_OFFLINE_TENSOR_TILE) {
            const size_t column_end = column_block + PL_OFFLINE_TENSOR_TILE < output.columns
                ? column_block + PL_OFFLINE_TENSOR_TILE : output.columns;
            for (size_t row = row_block; row < row_end; ++row) {
                for (size_t column = column_block; column < column_end; ++column) {
                    output.data[row * output.stride + column] = 0.0F;
                }
            }
            for (inner_block = 0u; inner_block < left.columns;
                 inner_block += PL_OFFLINE_TENSOR_TILE) {
                const size_t inner_end = inner_block + PL_OFFLINE_TENSOR_TILE < left.columns
                    ? inner_block + PL_OFFLINE_TENSOR_TILE : left.columns;
                for (size_t row = row_block; row < row_end; ++row) {
                    for (size_t inner = inner_block; inner < inner_end; ++inner) {
                        const float left_value = left.data[row * left.stride + inner];
                        const float *right_row = right.data + inner * right.stride;
                        float *output_row = output.data + row * output.stride;
                        for (size_t column = column_block; column < column_end; ++column) {
                            output_row[column] += left_value * right_row[column];
                        }
                    }
                }
            }
        }
    }
    return PL_OFFLINE_TENSOR_OK;
}

const char *pl_offline_tensor_status_name(pl_offline_tensor_status status)
{
    switch (status) {
        case PL_OFFLINE_TENSOR_OK: return "ok";
        case PL_OFFLINE_TENSOR_INVALID_ARGUMENT: return "invalid_argument";
        case PL_OFFLINE_TENSOR_INVALID_SHAPE: return "invalid_shape";
        case PL_OFFLINE_TENSOR_CAPACITY: return "capacity";
        case PL_OFFLINE_TENSOR_NUMERIC_RANGE: return "numeric_range";
        default: return "unknown";
    }
}
