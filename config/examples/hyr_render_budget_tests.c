#include "hyr_render_budget.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
int main(void) {
    uint64_t bytes = 0u, frame_ns = 0u, usable_ns = 0u;
    assert(hyr_render_rgba16f_surface_bytes(1920u,1080u,1u,&bytes)==HYR_RENDER_BUDGET_OK);
    assert(bytes == UINT64_C(16588800));
    assert(hyr_render_rgba16f_surface_bytes(1920u,1080u,4u,&bytes)==HYR_RENDER_BUDGET_OK);
    assert(bytes == UINT64_C(66355200));
    assert(hyr_render_rgba16f_surface_bytes(0u,1080u,1u,&bytes)==HYR_RENDER_BUDGET_INVALID);
    assert(hyr_render_rgba16f_surface_bytes(1920u,1080u,3u,&bytes)==HYR_RENDER_BUDGET_INVALID);
    assert(hyr_render_rgba16f_surface_bytes(16385u,1u,1u,&bytes)==HYR_RENDER_BUDGET_INVALID);
    assert(hyr_render_frame_budget_ns(60u,10u,&frame_ns,&usable_ns)==HYR_RENDER_BUDGET_OK);
    assert(frame_ns == UINT64_C(16666666) && usable_ns == UINT64_C(14999999));
    assert(hyr_render_frame_budget_ns(29u,0u,&frame_ns,&usable_ns)==HYR_RENDER_BUDGET_INVALID);
    assert(hyr_render_frame_budget_ns(60u,51u,&frame_ns,&usable_ns)==HYR_RENDER_BUDGET_INVALID);
    puts("HYR render budget tests: PASS");
    return 0;
}
