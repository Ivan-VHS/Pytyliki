#include "offline_tensor.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

static void test_matrix_multiply(void)
{
    const float left_values[] = { 1.0F, 2.0F, 3.0F, 4.0F, 5.0F, 6.0F };
    const float right_values[] = { 7.0F, 8.0F, 9.0F, 10.0F, 11.0F, 12.0F };
    float output_values[4] = { 0.0F, 0.0F, 0.0F, 0.0F };
    const pl_offline_tensor_const_f32 left = { left_values, 2u, 3u, 3u };
    const pl_offline_tensor_const_f32 right = { right_values, 3u, 2u, 2u };
    const pl_offline_tensor_f32 output = { output_values, 2u, 2u, 2u };

    assert(pl_offline_tensor_matmul_f32(left, right, output) == PL_OFFLINE_TENSOR_OK);
    assert(output_values[0] == 58.0F);
    assert(output_values[1] == 64.0F);
    assert(output_values[2] == 139.0F);
    assert(output_values[3] == 154.0F);
}

static void test_strided_views(void)
{
    const float left_values[] = { 1.0F, 2.0F, -99.0F, 3.0F, 4.0F, -99.0F };
    const float right_values[] = { 5.0F, 6.0F, -99.0F, 7.0F, 8.0F, -99.0F };
    float output_values[] = { 0.0F, 0.0F, -1.0F, 0.0F, 0.0F, -1.0F };
    const pl_offline_tensor_const_f32 left = { left_values, 2u, 2u, 3u };
    const pl_offline_tensor_const_f32 right = { right_values, 2u, 2u, 3u };
    const pl_offline_tensor_f32 output = { output_values, 2u, 2u, 3u };

    assert(pl_offline_tensor_matmul_f32(left, right, output) == PL_OFFLINE_TENSOR_OK);
    assert(output_values[0] == 19.0F && output_values[1] == 22.0F);
    assert(output_values[3] == 43.0F && output_values[4] == 50.0F);
    assert(output_values[2] == -1.0F && output_values[5] == -1.0F);
}

static void test_rejects_bad_shapes_aliases_and_numbers(void)
{
    const float left_values[] = { 1.0F, 2.0F, 3.0F, 4.0F };
    const float wrong_values[] = { 1.0F, 2.0F, 3.0F };
    float output_values[4] = { 0.0F };
    const pl_offline_tensor_const_f32 left = { left_values, 2u, 2u, 2u };
    pl_offline_tensor_const_f32 wrong = { wrong_values, 3u, 1u, 1u };
    pl_offline_tensor_f32 output = { output_values, 2u, 2u, 2u };

    assert(pl_offline_tensor_matmul_f32(left, wrong, output) == PL_OFFLINE_TENSOR_INVALID_SHAPE);
    wrong.rows = 2u;
    wrong.columns = 2u;
    wrong.stride = 2u;
    assert(pl_offline_tensor_matmul_f32(left, wrong, output) == PL_OFFLINE_TENSOR_INVALID_ARGUMENT);

    output.data = (float *)left_values;
    assert(pl_offline_tensor_matmul_f32(left, left, output) == PL_OFFLINE_TENSOR_INVALID_ARGUMENT);

    {
        const float non_finite[] = { 1.0F, NAN, 2.0F, 3.0F };
        const pl_offline_tensor_const_f32 invalid = { non_finite, 2u, 2u, 2u };
        output.data = output_values;
        assert(pl_offline_tensor_matmul_f32(invalid, left, output) ==
               PL_OFFLINE_TENSOR_NUMERIC_RANGE);
    }

    {
        const pl_offline_tensor_const_f32 excessive = {
            left_values, (size_t)PL_OFFLINE_TENSOR_MAX_ELEMENTS + 1u, 1u, 1u
        };
        assert(pl_offline_tensor_matmul_f32(excessive, left, output) ==
               PL_OFFLINE_TENSOR_INVALID_ARGUMENT);
    }
}

int main(void)
{
    test_matrix_multiply();
    test_strided_views();
    test_rejects_bad_shapes_aliases_and_numbers();
    puts("Pytyliki offline CPU tensor contracts passed.");
    return 0;
}
