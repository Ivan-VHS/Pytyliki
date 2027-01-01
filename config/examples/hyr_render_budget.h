#ifndef PYTYLIKI_HYR_RENDER_BUDGET_H
#define PYTYLIKI_HYR_RENDER_BUDGET_H
#include <stdint.h>
typedef enum HyrRenderBudgetStatus {
    HYR_RENDER_BUDGET_OK = 0,
    HYR_RENDER_BUDGET_INVALID,
    HYR_RENDER_BUDGET_OVERFLOW
} HyrRenderBudgetStatus;
HyrRenderBudgetStatus hyr_render_rgba16f_surface_bytes(
    uint32_t width, uint32_t height, uint16_t samples, uint64_t *out_bytes);
HyrRenderBudgetStatus hyr_render_frame_budget_ns(
    uint32_t target_hz, uint32_t margin_percent,
    uint64_t *out_frame_ns, uint64_t *out_usable_ns);
#endif
