#ifndef PYTYLIKI_SOFTGPU_CPU_H
#define PYTYLIKI_SOFTGPU_CPU_H

#include <stddef.h>
#include <stdint.h>
#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_CPU_MAX_WORKERS 32u

enum {
    PL_SG_CPU_SSE2 = 1u << 0,
    PL_SG_CPU_AVX2 = 1u << 1,
    PL_SG_CPU_NEON = 1u << 2
};

typedef struct {
    uint32_t feature_bits;
    uint32_t logical_processors;
    uint32_t recommended_workers;
    uint32_t reserved;
} pl_sg_cpu_info;

typedef void (*pl_sg_range_fn)(size_t begin, size_t end, void *user_data);

pl_sg_status pl_sg_cpu_query(pl_sg_cpu_info *info);
pl_sg_status pl_sg_parallel_for(size_t count, size_t grain,
                                uint32_t worker_limit,
                                pl_sg_range_fn callback,
                                void *user_data,
                                uint32_t *workers_used);
void pl_sg_simd_vector_add_f32(float *destination, const float *left,
                               const float *right, size_t count);

#ifdef __cplusplus
}
#endif
#endif
