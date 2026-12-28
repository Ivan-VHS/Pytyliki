#ifndef PYTYLIKI_OFFLINE_TENSOR_H
#define PYTYLIKI_OFFLINE_TENSOR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PL_OFFLINE_TENSOR_ABI_VERSION 1u
#define PL_OFFLINE_TENSOR_MAX_ELEMENTS 16777216u
#define PL_OFFLINE_TENSOR_TILE 32u

typedef enum pl_offline_tensor_status {
    PL_OFFLINE_TENSOR_OK = 0,
    PL_OFFLINE_TENSOR_INVALID_ARGUMENT = -1,
    PL_OFFLINE_TENSOR_INVALID_SHAPE = -2,
    PL_OFFLINE_TENSOR_CAPACITY = -3,
    PL_OFFLINE_TENSOR_NUMERIC_RANGE = -4
} pl_offline_tensor_status;

typedef struct pl_offline_tensor_const_f32 {
    const float *data;
    size_t rows;
    size_t columns;
    size_t stride;
} pl_offline_tensor_const_f32;

typedef struct pl_offline_tensor_f32 {
    float *data;
    size_t rows;
    size_t columns;
    size_t stride;
} pl_offline_tensor_f32;

/*
 * Deterministic, allocation-free local CPU matrix multiplication.
 * Views are row-major; stride is measured in floats. The output must not
 * overlap either input. Callers own and size every buffer.
 */
pl_offline_tensor_status pl_offline_tensor_matmul_f32(
    pl_offline_tensor_const_f32 left,
    pl_offline_tensor_const_f32 right,
    pl_offline_tensor_f32 output
);

const char *pl_offline_tensor_status_name(pl_offline_tensor_status status);

#ifdef __cplusplus
}
#endif

#endif
