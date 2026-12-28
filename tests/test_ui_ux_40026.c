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

    /* Teal Industrial pairings: readable text and dark ink on the primary. */
    assert(pl_ui_contrast_ratio_rgb(215,217,206,19,80,91) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(4,4,4,17,157,164) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(4,4,4,215,217,206) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(19,80,91,215,217,206) >= 4.5);

    /* Diagnostic/status colors retain their existing domain semantics. */
    assert(pl_ui_contrast_ratio_rgb(255,119,119,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(110,218,163,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,215,0,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(121,184,255,16,16,16) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(45,33,27,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(110,90,78,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(255,255,255,150,56,47) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(55,98,71,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(129,92,46,251,248,241) >= 4.5);
    assert(pl_ui_contrast_ratio_rgb(53,94,112,251,248,241) >= 4.5);

    assert(pl_ui_preferred_target_px() == 44u);
    assert(pl_ui_clamp_font_size(14) == 14);
    assert(pl_ui_clamp_font_size(5) == 10);
    assert(pl_ui_clamp_font_size(50) == 20);
    assert(isfinite(pl_ui_contrast_ratio_rgb(0,0,0,0,0,0)));
    /* Generic contrast and target-size policies remain covered above. */
    return 0;
}
