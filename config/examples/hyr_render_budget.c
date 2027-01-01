#include "hyr_render_budget.h"
#include <stddef.h>
#define HYR_RENDER_MAX_DIMENSION 16384u
#define HYR_RENDER_BYTES_PER_PIXEL 8u
#define HYR_RENDER_NS_PER_SECOND UINT64_C(1000000000)
static int valid_samples(uint16_t samples) {
    return samples == 1u || samples == 2u || samples == 4u || samples == 8u;
}
HyrRenderBudgetStatus hyr_render_rgba16f_surface_bytes(
    uint32_t width, uint32_t height, uint16_t samples, uint64_t *out_bytes) {
    uint64_t pixels;
    uint64_t bytes;
    if (out_bytes == NULL || width == 0u || height == 0u ||
        width > HYR_RENDER_MAX_DIMENSION || height > HYR_RENDER_MAX_DIMENSION ||
        !valid_samples(samples)) return HYR_RENDER_BUDGET_INVALID;
    pixels = (uint64_t)width * (uint64_t)height;
    if (pixels > UINT64_MAX / HYR_RENDER_BYTES_PER_PIXEL) return HYR_RENDER_BUDGET_OVERFLOW;
    bytes = pixels * HYR_RENDER_BYTES_PER_PIXEL;
    if (bytes > UINT64_MAX / samples) return HYR_RENDER_BUDGET_OVERFLOW;
    *out_bytes = bytes * samples;
    return HYR_RENDER_BUDGET_OK;
}
HyrRenderBudgetStatus hyr_render_frame_budget_ns(
    uint32_t target_hz, uint32_t margin_percent,
    uint64_t *out_frame_ns, uint64_t *out_usable_ns) {
    uint64_t frame_ns;
    if (out_frame_ns == NULL || out_usable_ns == NULL ||
        target_hz < 30u || target_hz > 1000u || margin_percent > 50u) {
        return HYR_RENDER_BUDGET_INVALID;
    }
    frame_ns = HYR_RENDER_NS_PER_SECOND / target_hz;
    *out_frame_ns = frame_ns;
    *out_usable_ns = (frame_ns * (100u - margin_percent)) / 100u;
    return HYR_RENDER_BUDGET_OK;
}
