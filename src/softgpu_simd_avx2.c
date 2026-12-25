#include <immintrin.h>
#include <stddef.h>

#if defined(_MSC_VER)
__declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
__attribute__((target("avx2"), noinline))
#endif
void pl_sg_avx2_vector_add_f32(float *destination, const float *left,
                               const float *right, size_t count) {
    size_t i = 0u;
    const size_t simd_count = count - (count % 8u);
    for (; i < simd_count; i += 8u) {
        const __m256 a = _mm256_loadu_ps(left + i);
        const __m256 b = _mm256_loadu_ps(right + i);
        _mm256_storeu_ps(destination + i, _mm256_add_ps(a, b));
    }
    for (; i < count; ++i) {
        destination[i] = left[i] + right[i];
    }
}
