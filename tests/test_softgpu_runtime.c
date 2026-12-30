#include "softgpu_runtime.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void test_catalogue_and_limits(void) {
    pl_sg_gpu_model_info model;
    pl_sg_gpu_runtime runtime = {0};
    assert(pl_sg_gpu_model_count() == 2u);
    assert(pl_sg_gpu_model_get(PL_SG_GPU_MODEL_NVIDIA_RTX_3090, &model) == PL_SG_OK);
    assert(strcmp(model.architecture, "Ampere") == 0);
    assert(strcmp(model.catalog_target_generation, "RTX 30") == 0);
    assert(model.generation_distance == 2u);
    assert(model.nominal_vram_bytes == UINT64_C(24) * 1024u * 1024u * 1024u);
    assert(pl_sg_gpu_model_get(PL_SG_GPU_MODEL_AMD_RX_6950_XT, &model) == PL_SG_OK);
    assert(strcmp(model.architecture, "RDNA 2") == 0);
    assert(model.nominal_vram_bytes == UINT64_C(16) * 1024u * 1024u * 1024u);
    assert(pl_sg_gpu_runtime_init(&runtime, PL_SG_GPU_MODEL_AMD_RX_6950_XT,
        UINT64_C(16) * 1024u * 1024u * 1024u + 1u, 4096u) == PL_SG_ERR_ARGUMENT);
    assert(pl_sg_gpu_runtime_init(&runtime, PL_SG_GPU_MODEL_NVIDIA_RTX_3090,
        4096u, 4096u) == PL_SG_OK);
    assert(pl_sg_gpu_runtime_destroy(&runtime) == PL_SG_OK);
}

static void test_compute_and_fence(void) {
    pl_sg_gpu_runtime runtime = {0};
    pl_sg_gpu_handle a, b, out;
    const float lhs[4] = {1, 2, 3, 4};
    const float rhs[4] = {5, 6, 7, 8};
    float result[4] = {0};
    uint64_t fence = 0;
    int signalled = 0;
    assert(pl_sg_gpu_runtime_init(&runtime, PL_SG_GPU_MODEL_NVIDIA_RTX_3090,
        1u << 20, 1u << 20) == PL_SG_OK);
    assert(pl_sg_gpu_buffer_create(&runtime, sizeof(lhs), &a) == PL_SG_OK);
    assert(pl_sg_gpu_buffer_create(&runtime, sizeof(rhs), &b) == PL_SG_OK);
    assert(pl_sg_gpu_buffer_create(&runtime, sizeof(result), &out) == PL_SG_OK);
    assert(pl_sg_gpu_resource_write(&runtime, a, 0, lhs, sizeof(lhs)) == PL_SG_OK);
    assert(pl_sg_gpu_resource_write(&runtime, b, 0, rhs, sizeof(rhs)) == PL_SG_OK);
    assert(pl_sg_gpu_enqueue_vector_add_f32(&runtime, out, 0, a, 0, b, 0, 4) == PL_SG_OK);
    assert(pl_sg_gpu_resource_read(&runtime, out, 0, result, sizeof(result)) == PL_SG_ERR_STATE);
    assert(pl_sg_gpu_submit(&runtime, &fence) == PL_SG_OK && fence == 1u);
    assert(pl_sg_gpu_fence_signalled(&runtime, fence, &signalled) == PL_SG_OK);
    assert(signalled == 1);
    assert(pl_sg_gpu_resource_read(&runtime, out, 0, result, sizeof(result)) == PL_SG_OK);
    assert(result[0] == 6 && result[1] == 8 && result[2] == 10 && result[3] == 12);
    assert(pl_sg_gpu_runtime_destroy(&runtime) == PL_SG_OK);
}

static void test_raster_and_evidence(void) {
    pl_sg_gpu_runtime runtime = {0};
    pl_sg_gpu_handle surface;
    const uint8_t background[4] = {0, 0, 0, 255};
    const uint8_t foreground[4] = {220, 80, 30, 255};
    uint8_t pixels[8u * 8u * 4u];
    size_t center = ((size_t)3u * 8u + 4u) * 4u;
    uint64_t fence = 0;
    pl_sg_gpu_runtime_info info;
    FILE *report;
    char output[2048];
    size_t length;
    assert(pl_sg_gpu_runtime_init(&runtime, PL_SG_GPU_MODEL_AMD_RX_6950_XT,
        4096u, 4096u) == PL_SG_OK);
    assert(pl_sg_gpu_surface_create_rgba8(&runtime, 8, 8, &surface) == PL_SG_OK);
    assert(pl_sg_gpu_enqueue_surface_clear_rgba8(&runtime, surface, background) == PL_SG_OK);
    assert(pl_sg_gpu_enqueue_triangle_rgba8(&runtime, surface,
        PL_SG_FIXED_ONE, PL_SG_FIXED_ONE,
        7 * PL_SG_FIXED_ONE, PL_SG_FIXED_ONE,
        4 * PL_SG_FIXED_ONE, 7 * PL_SG_FIXED_ONE, foreground) == PL_SG_OK);
    assert(pl_sg_gpu_submit(&runtime, &fence) == PL_SG_OK && fence == 2u);
    assert(pl_sg_gpu_resource_read(&runtime, surface, 0, pixels, sizeof(pixels)) == PL_SG_OK);
    assert(pixels[center] == foreground[0] && pixels[center + 3u] == foreground[3]);
    assert(pl_sg_gpu_runtime_query(&runtime, &info) == PL_SG_OK);
    assert(info.hardware_accelerated == 0u && info.host_memory_backed == 1u);
    report = tmpfile();
    assert(report != NULL);
    assert(pl_sg_gpu_write_report(report, &runtime) == PL_SG_OK);
    assert(fflush(report) == 0 && fseek(report, 0, SEEK_SET) == 0);
    length = fread(output, 1, sizeof(output) - 1u, report);
    output[length] = '\0';
    assert(strstr(output, "\"physical_vram_bytes\": 0") != NULL);
    assert(strstr(output, "\"hardware_accelerated\": false") != NULL);
    assert(strstr(output, "\"generation_distance\": 2") != NULL);
    assert(fclose(report) == 0);
    assert(pl_sg_gpu_runtime_destroy(&runtime) == PL_SG_OK);
}

int main(void) {
    test_catalogue_and_limits();
    test_compute_and_fence();
    test_raster_and_evidence();
    puts("Pytyliki Software GPU Runtime v2 tests passed.");
    return 0;
}
