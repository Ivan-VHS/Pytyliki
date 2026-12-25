#include "softgpu_pipeline.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    pl_sg_context context;
    uint8_t pixels[16u * 16u * 4u];
    float depths[16u * 16u];
    pl_sg_surface_rgba8 colour = {
        pixels, sizeof(pixels), 16u, 16u, 16u * 4u
    };
    pl_sg_depth_surface depth = {
        depths, 16u * 16u, 16u, 16u, 16u
    };
    const uint8_t clear[4] = {0u, 0u, 0u, 255u};
    const pl_sg_pipeline_state opaque = {1u, 1u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
    const pl_sg_pipeline_state blended = {1u, 1u, 1u, 0u, 0u, 0u, 0u, 0u, 0u};
    const pl_sg_vertex_rgba near_triangle[3] = {
        {2.0f, 2.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
        {14.0f, 2.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
        {8.0f, 14.0f, 0.25f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f}
    };
    const pl_sg_vertex_rgba far_triangle[3] = {
        {2.0f, 2.0f, 0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f},
        {14.0f, 2.0f, 0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f},
        {8.0f, 14.0f, 0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f}
    };
    const pl_sg_vertex_rgba half_green[3] = {
        {2.0f, 2.0f, 0.1f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f},
        {14.0f, 2.0f, 0.1f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f},
        {8.0f, 14.0f, 0.1f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 0.0f}
    };
    size_t center = ((size_t)6u * 16u + 8u) * 4u;

    assert(pl_sg_init(&context, UINT64_C(65536)) == PL_SG_OK);
    assert(pl_sg_surface_clear_rgba8(&context, &colour, clear) == PL_SG_OK);
    assert(pl_sg_depth_surface_validate(&depth) == PL_SG_OK);
    assert(pl_sg_depth_surface_clear(&depth, 1.0f) == PL_SG_OK);
    assert(pl_sg_pipeline_draw_triangle_rgba8(
        &context, &colour, &depth, &opaque, near_triangle) == PL_SG_OK);
    assert(pixels[center] > 240u && pixels[center + 2u] == 0u);
    assert(depths[(size_t)6u * 16u + 8u] < 0.3f);
    assert(pl_sg_pipeline_draw_triangle_rgba8(
        &context, &colour, &depth, &opaque, far_triangle) == PL_SG_OK);
    assert(pixels[center] > 240u && pixels[center + 2u] == 0u);
    assert(pl_sg_pipeline_draw_triangle_rgba8(
        &context, &colour, &depth, &blended, half_green) == PL_SG_OK);
    assert(pixels[center + 1u] > 100u);
    assert(context.completed_commands >= 3u);

    {
        uint8_t texture_pixels[2u * 2u * 4u] = {
            0u, 0u, 255u, 255u, 0u, 0u, 255u, 255u,
            0u, 0u, 255u, 255u, 0u, 0u, 255u, 255u
        };
        const uint8_t background[4] = {0u, 0u, 0u, 255u};
        const pl_sg_texture_rgba8 texture = {
            texture_pixels, sizeof(texture_pixels), 2u, 2u, 8u,
            PL_SG_TEXTURE_LINEAR, PL_SG_TEXTURE_CLAMP
        };
        const pl_sg_pipeline_state scissored = {
            0u, 0u, 0u, 0u, 1u, 6u, 5u, 6u, 6u
        };
        const pl_sg_vertex_rgba textured_triangle[3] = {
            {0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f},
            {15.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},
            {8.0f, 15.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 1.0f}
        };
        assert(pl_sg_texture_validate(&texture) == PL_SG_OK);
        assert(pl_sg_surface_clear_rgba8(&context, &colour, background) == PL_SG_OK);
        assert(pl_sg_pipeline_draw_triangle_textured_rgba8(
            &context, &colour, NULL, &texture, &scissored,
            textured_triangle) == PL_SG_OK);
        center = ((size_t)6u * 16u + 8u) * 4u;
        assert(pixels[center + 2u] > 240u);
        assert(pixels[center] == 0u);
        assert(pixels[0] == background[0]);
        assert(pl_sg_texture_validate(NULL) == PL_SG_ERR_ARGUMENT);

        {
            uint8_t before[sizeof(pixels)];
            const pl_sg_pipeline_state outside_scissor = {
                0u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 2u
            };
            const pl_sg_vertex_rgba offscreen_triangle[3] = {
                {4.0f, 4.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f},
                {12.0f, 4.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f},
                {8.0f, 12.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 1.0f}
            };
            assert(pl_sg_surface_clear_rgba8(&context, &colour, background) == PL_SG_OK);
            (void)memcpy(before, pixels, sizeof(before));
            assert(pl_sg_pipeline_draw_triangle_textured_rgba8(
                &context, &colour, NULL, &texture, &outside_scissor,
                offscreen_triangle) == PL_SG_OK);
            assert(memcmp(before, pixels, sizeof(before)) == 0);
        }
    }

    puts("Pytyliki Software GPU pipeline tests passed.");
    return 0;
}
