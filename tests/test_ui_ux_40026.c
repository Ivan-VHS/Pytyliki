#include "ui_ux_policy.h"

#include <assert.h>
#include <math.h>

int main(void) {
    assert(pl_ui_contrast_ratio_rgb(255,255,255,10,30,70) >= 7.0);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,0,57,166) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(128,128,128,255,255,255) < 4.5);
    assert(pl_ui_text_contrast_meets(255,255,255,0,57,166,0));
    assert(pl_ui_text_contrast_meets(128,128,128,255,255,255,1));
    assert(!pl_ui_text_contrast_meets(128,128,128,255,255,255,0));
    /* Imperial Noir & Glass: high-contrast content, gold action and semantic status hues. */
    assert(pl_ui_contrast_ratio_rgb(255,255,255,5,5,5) >= 7.0);
    assert(pl_ui_contrast_ratio_rgb(163,163,163,5,5,5) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,255,215,0) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,255,119,119) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,110,218,163) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,121,184,255) >= 4.5);
    /* Warm-paper Mora light profile: readable body copy and action text. */
    assert(pl_ui_contrast_ratio_rgb(43,33,24,247,241,230) >= 7.0);
    assert(pl_ui_contrast_ratio_rgb(109,94,78,247,241,230) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,128,84,0) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,166,61,54) >= 4.5);
    assert(pl_ui_preferred_target_px() == PL_UI_MIN_TARGET_PX);
    assert(PL_UI_SPACE_BASE_PX == 4u);
    assert(PL_UI_FOCUS_RING_PX == 2u);
    assert(pl_ui_spacing_px(0u) == 0u);
    assert(pl_ui_spacing_px(1u) == 4u);
    assert(pl_ui_spacing_px(3u) == 12u);
    assert(pl_ui_spacing_px(6u) == 32u);
    assert(pl_ui_spacing_px(99u) == 48u);
    assert(pl_ui_motion_duration_ms(180u, 0, 0) == 180u);
    assert(pl_ui_motion_duration_ms(900u, 0, 0) == PL_UI_MOTION_CONTEXT_MAX_MS);
    assert(pl_ui_motion_duration_ms(380u, 1, 0) == 0u);
    assert(pl_ui_motion_duration_ms(380u, 0, 1) == PL_UI_MOTION_ECO_MAX_MS);
    assert(pl_ui_clamp_font_size(14) == 14);
    assert(pl_ui_clamp_font_size(5) == 10);
    assert(pl_ui_clamp_font_size(50) == 20);
    assert(isfinite(pl_ui_contrast_ratio_rgb(0,0,0,0,0,0)));
    return 0;
}
