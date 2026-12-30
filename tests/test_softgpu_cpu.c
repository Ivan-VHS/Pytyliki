#include "softgpu_cpu.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void fill_range(size_t begin, size_t end, void *opaque) {
    uint32_t *values = (uint32_t *)opaque;
    size_t i;
    for (i = begin; i < end; ++i) {
        values[i] = (uint32_t)(i * 3u + 7u);
    }
}

int main(void) {
    pl_sg_cpu_info cpu;
    pl_sg_context context;
    const size_t count = 16387u;
    float *left = (float *)malloc(count * sizeof(float));
    float *right = (float *)malloc(count * sizeof(float));
    float *output = (float *)malloc(count * sizeof(float));
    uint32_t *ranges = (uint32_t *)calloc(count, sizeof(uint32_t));
    uint32_t workers_used = 0u;
    size_t i;

    assert(left != NULL && right != NULL && output != NULL && ranges != NULL);
    assert(pl_sg_cpu_query(&cpu) == PL_SG_OK);
    assert(cpu.logical_processors > 0u);
    assert(cpu.recommended_workers > 0u);
    assert(cpu.recommended_workers <= PL_SG_CPU_MAX_WORKERS);
    for (i = 0u; i < count; ++i) {
        left[i] = (float)i * 0.25f;
        right[i] = (float)(count - i) * 0.5f;
    }
    assert(pl_sg_init(&context, UINT64_C(1048576)) == PL_SG_OK);
    assert(pl_sg_vector_add_f32_ex(&context, output, left, right,
                                    count, 4u) == PL_SG_OK);
    for (i = 0u; i < count; ++i) {
        assert(output[i] == left[i] + right[i]);
    }
    {
        float overlapping[8] = {0};
        const float values[4] = {1.0f, 2.0f, 3.0f, 4.0f};
        assert(pl_sg_vector_add_f32_ex(&context, &overlapping[1],
            overlapping, values, 4u, 1u) == PL_SG_ERR_ARGUMENT);
    }

    assert(pl_sg_parallel_for(count, 256u, 4u, fill_range, ranges,
                               &workers_used) == PL_SG_OK);
    assert(workers_used >= 1u && workers_used <= 4u);
    for (i = 0u; i < count; ++i) {
        assert(ranges[i] == (uint32_t)(i * 3u + 7u));
    }

    {
        const float a[] = {1, 2, 3, 4, 5, 6};
        const float b[] = {7, 8, 9, 10, 11, 12};
        float result[4] = {0, 0, 0, 0};
        assert(pl_sg_matrix_multiply_f32_ex(
            &context, result, a, b, 2u, 3u, 2u, 2u) == PL_SG_OK);
        assert(result[0] == 58.0f && result[1] == 64.0f);
        assert(result[2] == 139.0f && result[3] == 154.0f);
    }

    free(ranges);
    free(output);
    free(right);
    free(left);
    puts("Pytyliki SIMD and parallel CPU tests passed.");
    return 0;
}
