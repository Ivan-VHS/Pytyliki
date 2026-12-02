#ifndef PYTYLIKI_UI_UX_POLICY_H
#define PYTYLIKI_UI_UX_POLICY_H

#include <stdint.h>
#include <math.h>
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Shared geometry and motion contract. Index 0..7 maps to 0,4,8,12,16,24,32,48 px. */
#define PL_UI_SPACE_BASE_PX 4u
#define PL_UI_MIN_TARGET_PX 44u
#define PL_UI_FOCUS_RING_PX 2u
#define PL_UI_MOTION_FEEDBACK_MIN_MS 80u
#define PL_UI_MOTION_FEEDBACK_MAX_MS 140u
#define PL_UI_MOTION_PANEL_MAX_MS 240u
#define PL_UI_MOTION_CONTEXT_MAX_MS 380u
#define PL_UI_MOTION_ECO_MAX_MS 80u

/* UI-only accessibility helpers; never call from DSP or processing workers. */
static inline double pl_ui_linear_channel(uint8_t value) {
    const double channel = (double)value / 255.0;
    return channel <= 0.04045
        ? channel / 12.92
        : pow((channel + 0.055) / 1.055, 2.4);
}

static inline double pl_ui_relative_luminance(uint8_t red, uint8_t green, uint8_t blue) {
    return 0.2126 * pl_ui_linear_channel(red)
         + 0.7152 * pl_ui_linear_channel(green)
         + 0.0722 * pl_ui_linear_channel(blue);
}

static inline double pl_ui_contrast_ratio_rgb(
    uint8_t fr, uint8_t fg, uint8_t fb,
    uint8_t br, uint8_t bg, uint8_t bb
) {
    const double foreground = pl_ui_relative_luminance(fr, fg, fb);
    const double background = pl_ui_relative_luminance(br, bg, bb);
    const double lighter = foreground > background ? foreground : background;
    const double darker = foreground > background ? background : foreground;
    return (lighter + 0.05) / (darker + 0.05);
}

static inline int pl_ui_text_contrast_meets(
    uint8_t fr, uint8_t fg, uint8_t fb,
    uint8_t br, uint8_t bg, uint8_t bb,
    int large_text
) {
    return pl_ui_contrast_ratio_rgb(fr, fg, fb, br, bg, bb) >= (large_text ? 3.0 : 4.5);
}

/* Convert logical UI pixels to physical pixels for the current monitor DPI. */
static inline int pl_ui_scale_logical_px(int logical_px, uint32_t dpi) {
    if (logical_px <= 0 || dpi == 0u) return 0;
    const uint64_t scaled = ((uint64_t)(unsigned int)logical_px * (uint64_t)dpi + 48u) / 96u;
    return scaled > (uint64_t)INT_MAX ? INT_MAX : (int)scaled;
}

static inline unsigned int pl_ui_preferred_target_px(void) { return PL_UI_MIN_TARGET_PX; }

static inline unsigned int pl_ui_spacing_px(unsigned int index) {
    static const unsigned int scale[] = {0u, 4u, 8u, 12u, 16u, 24u, 32u, 48u};
    return index < (unsigned int)(sizeof(scale) / sizeof(scale[0]))
        ? scale[index] : scale[7];
}

/* Return a bounded presentation duration; this helper is UI-thread only. */
static inline unsigned int pl_ui_motion_duration_ms(
    unsigned int requested_ms, int reduce_motion, int eco_visuals
) {
    unsigned int duration = requested_ms > PL_UI_MOTION_CONTEXT_MAX_MS
        ? PL_UI_MOTION_CONTEXT_MAX_MS : requested_ms;
    if (reduce_motion) return 0u;
    if (eco_visuals && duration > PL_UI_MOTION_ECO_MAX_MS)
        return PL_UI_MOTION_ECO_MAX_MS;
    return duration;
}

static inline int pl_ui_clamp_font_size(int value) {
    if (value < 10) return 10;
    if (value > 20) return 20;
    return value;
}

#ifdef __cplusplus
}
#endif

#endif
