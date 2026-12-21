#include "ui_ux_policy.h"

#include <assert.h>
#include <math.h>

#ifdef _WIN32
#include <windows.h>
#include "../src/mora_theme.h"
#endif

int main(void) {
    assert(pl_ui_contrast_ratio_rgb(255,255,255,10,30,70) >= 7.0);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,0,57,166) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(128,128,128,255,255,255) < 4.5);
    assert(pl_ui_text_contrast_meets(255,255,255,0,57,166,0));
    assert(pl_ui_text_contrast_meets(128,128,128,255,255,255,1));
    assert(!pl_ui_text_contrast_meets(128,128,128,255,255,255,0));
    /* Imperial Noir: opaque work surfaces and gold actions retain AA contrast. */
    assert(pl_ui_contrast_ratio_rgb(255,255,255,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(216,216,216,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(163,163,163,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,255,215,0) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,216,192,160) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,119,119,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(110,218,163,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,215,0,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(121,184,255,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(45,33,27,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(110,90,78,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,97,45,34) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,150,56,47) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(55,98,71,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(129,92,46,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(53,94,112,251,248,241) >= 4.5);
    assert(pl_ui_preferred_target_px() == 44u);
    assert(pl_ui_clamp_font_size(14) == 14);
    assert(pl_ui_clamp_font_size(5) == 10);
    assert(pl_ui_clamp_font_size(50) == 20);
    assert(isfinite(pl_ui_contrast_ratio_rgb(0,0,0,0,0,0)));
#ifdef _WIN32
    /* Audio-derived roles stay tied to the Imperial Noir semantic palette. */
    assert(MORA_IMPERIAL_TONIC == MORA_IMPERIAL_PAGE);
    assert(MORA_IMPERIAL_MEDIANT == MORA_IMPERIAL_SECONDARY);
    assert(MORA_IMPERIAL_DOMINANT == MORA_IMPERIAL_BRAND);
    assert(MORA_IMPERIAL_ON_DOMINANT == MORA_IMPERIAL_ON_BRAND);
    /* Theme owner must define contrast-safe Warm Atelier roles for win_gui.c. */
    assert(MORA_IMPERIAL_PAGE != MORA_LIGHT_PAGE);
    assert(MORA_IMPERIAL_HEADER != MORA_LIGHT_HEADER);
    assert(MORA_IMPERIAL_SURFACE != MORA_LIGHT_SURFACE);
    assert(MORA_IMPERIAL_BRAND != MORA_LIGHT_BRAND);
    assert(MORA_IMPERIAL_ERROR != MORA_LIGHT_ERROR);
    assert(MORA_IMPERIAL_BRAND == RGB(232,190,118));
    assert(MORA_IMPERIAL_GLASS == RGB(24,21,17));
    assert(MORA_IMPERIAL_GLASS_ELEVATED == RGB(37,32,26));
    assert(MORA_IMPERIAL_BORDER == RGB(90,73,55));
    assert(MORA_IMPERIAL_BORDER != MORA_LIGHT_BORDER);
    assert(pl_ui_contrast_ratio_rgb(
        GetRValue(MORA_IMPERIAL_TEXT), GetGValue(MORA_IMPERIAL_TEXT), GetBValue(MORA_IMPERIAL_TEXT),
        GetRValue(MORA_IMPERIAL_SURFACE), GetGValue(MORA_IMPERIAL_SURFACE), GetBValue(MORA_IMPERIAL_SURFACE)
    ) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(
        GetRValue(MORA_IMPERIAL_ON_BRAND), GetGValue(MORA_IMPERIAL_ON_BRAND), GetBValue(MORA_IMPERIAL_ON_BRAND),
        GetRValue(MORA_IMPERIAL_BRAND), GetGValue(MORA_IMPERIAL_BRAND), GetBValue(MORA_IMPERIAL_BRAND)
    ) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(
        GetRValue(MORA_LIGHT_MUTED), GetGValue(MORA_LIGHT_MUTED), GetBValue(MORA_LIGHT_MUTED),
        GetRValue(MORA_LIGHT_SURFACE), GetGValue(MORA_LIGHT_SURFACE), GetBValue(MORA_LIGHT_SURFACE)
    ) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(243,237,228,24,21,17) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(33,24,15,232,190,118) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(143,198,160,12,11,9) >= 4.5);
    assert(MORA_AMBER_PAGE == MORA_IMPERIAL_PAGE);
    assert(MORA_DARK_BRAND == MORA_IMPERIAL_BRAND);
#endif
    return 0;
}
