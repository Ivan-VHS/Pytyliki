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
    /* MORA Dark: mineral surfaces, gold command action and distinct status roles. */
    assert(pl_ui_contrast_ratio_rgb(245,245,245,5,5,5) >= 7.0);
    assert(pl_ui_contrast_ratio_rgb(151,155,164,5,5,5) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,255,215,0) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,180,35,50) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(7,7,7,34,197,94) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,215,0,5,5,5) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(239,68,68,5,5,5) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(96,165,250,5,5,5) >= 4.5);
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
