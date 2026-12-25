#include "softgpu_pipeline.h"

#include <math.h>
#include <stdint.h>

static int pl_sg_pipeline_mul_size(size_t left, size_t right, size_t *out) {
    if (out == NULL || (right != 0u && left > SIZE_MAX / right)) {
        return 0;
    }
    *out = left * right;
    return 1;
}

static float pl_sg_clamp01(float value) {
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

static uint8_t pl_sg_to_u8(float value) {
    float scaled = pl_sg_clamp01(value) * 255.0f;
    return (uint8_t)(scaled + 0.5f);
}

static double pl_sg_edge(double ax, double ay, double bx, double by,
                         double px, double py) {
    return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
}

static uint32_t pl_sg_texture_address(int64_t coordinate,
                                     uint32_t extent,
                                     uint32_t address_mode) {
    if (address_mode == PL_SG_TEXTURE_REPEAT) {
        int64_t wrapped = coordinate % (int64_t)extent;
        if (wrapped < 0) {
            wrapped += (int64_t)extent;
        }
        return (uint32_t)wrapped;
    }
    if (coordinate < 0) {
        return 0u;
    }
    if ((uint64_t)coordinate >= (uint64_t)extent) {
        return extent - 1u;
    }
    return (uint32_t)coordinate;
}

static void pl_sg_texture_fetch(const pl_sg_texture_rgba8 *texture,
                                int64_t x, int64_t y, float rgba[4]) {
    const uint32_t sx = pl_sg_texture_address(x, texture->width,
                                               texture->address_mode);
    const uint32_t sy = pl_sg_texture_address(y, texture->height,
                                               texture->address_mode);
    const uint8_t *pixel = texture->pixels +
        (size_t)sy * texture->stride_bytes + (size_t)sx * 4u;
    rgba[0] = (float)pixel[0] / 255.0f;
    rgba[1] = (float)pixel[1] / 255.0f;
    rgba[2] = (float)pixel[2] / 255.0f;
    rgba[3] = (float)pixel[3] / 255.0f;
}

static void pl_sg_texture_sample(const pl_sg_texture_rgba8 *texture,
                                 float u, float v, float rgba[4]) {
    if (texture->filter_mode == PL_SG_TEXTURE_NEAREST) {
        const int64_t x = (int64_t)floor((double)u * texture->width);
        const int64_t y = (int64_t)floor((double)v * texture->height);
        pl_sg_texture_fetch(texture, x, y, rgba);
    } else {
        const double fx = (double)u * texture->width - 0.5;
        const double fy = (double)v * texture->height - 0.5;
        const int64_t x0 = (int64_t)floor(fx);
        const int64_t y0 = (int64_t)floor(fy);
        const float tx = (float)(fx - (double)x0);
        const float ty = (float)(fy - (double)y0);
        float c00[4], c10[4], c01[4], c11[4];
        unsigned int channel;
        pl_sg_texture_fetch(texture, x0, y0, c00);
        pl_sg_texture_fetch(texture, x0 + 1, y0, c10);
        pl_sg_texture_fetch(texture, x0, y0 + 1, c01);
        pl_sg_texture_fetch(texture, x0 + 1, y0 + 1, c11);
        for (channel = 0u; channel < 4u; ++channel) {
            const float top = c00[channel] +
                (c10[channel] - c00[channel]) * tx;
            const float bottom = c01[channel] +
                (c11[channel] - c01[channel]) * tx;
            rgba[channel] = top + (bottom - top) * ty;
        }
    }
}

pl_sg_status pl_sg_texture_validate(const pl_sg_texture_rgba8 *texture) {
    size_t row_bytes;
    size_t required_bytes;
    if (texture == NULL || texture->pixels == NULL ||
        texture->width == 0u || texture->height == 0u ||
        texture->width > PL_SG_MAX_DIMENSION ||
        texture->height > PL_SG_MAX_DIMENSION ||
        texture->filter_mode > PL_SG_TEXTURE_LINEAR ||
        texture->address_mode > PL_SG_TEXTURE_REPEAT ||
        !pl_sg_pipeline_mul_size((size_t)texture->width, 4u, &row_bytes) ||
        (size_t)texture->stride_bytes < row_bytes ||
        !pl_sg_pipeline_mul_size((size_t)texture->height,
                                 (size_t)texture->stride_bytes,
                                 &required_bytes) ||
        required_bytes > texture->capacity_bytes) {
        return PL_SG_ERR_ARGUMENT;
    }
    return PL_SG_OK;
}

pl_sg_status pl_sg_depth_surface_validate(const pl_sg_depth_surface *depth) {
    size_t required;
    if (depth == NULL || depth->values == NULL ||
        depth->width == 0u || depth->height == 0u ||
        depth->width > PL_SG_MAX_DIMENSION ||
        depth->height > PL_SG_MAX_DIMENSION ||
        depth->stride_elements < depth->width ||
        !pl_sg_pipeline_mul_size(depth->height, depth->stride_elements, &required) ||
        required > depth->capacity_elements) {
        return PL_SG_ERR_ARGUMENT;
    }
    return PL_SG_OK;
}

pl_sg_status pl_sg_depth_surface_clear(pl_sg_depth_surface *depth, float value) {
    uint32_t y;
    if (pl_sg_depth_surface_validate(depth) != PL_SG_OK || !isfinite(value) ||
        value < 0.0f || value > 1.0f) {
        return PL_SG_ERR_ARGUMENT;
    }
    for (y = 0u; y < depth->height; ++y) {
        uint32_t x;
        float *row = depth->values + (size_t)y * depth->stride_elements;
        for (x = 0u; x < depth->width; ++x) {
            row[x] = value;
        }
    }
    return PL_SG_OK;
}

static void pl_sg_pipeline_account(pl_sg_context *context,
                                   uint64_t pixels, uint64_t bytes) {
    const uint64_t maximum = (uint64_t)INT64_MAX;
    if (context->completed_commands < maximum) {
        context->completed_commands += 1u;
    }
    if (context->scalar_operations <= maximum &&
        pixels <= maximum - context->scalar_operations) {
        context->scalar_operations += pixels;
    } else {
        context->scalar_operations = maximum;
    }
    if (context->bytes_touched <= maximum &&
        bytes <= maximum - context->bytes_touched) {
        context->bytes_touched += bytes;
    } else {
        context->bytes_touched = maximum;
    }
}

pl_sg_status pl_sg_pipeline_draw_triangle_textured_rgba8(
    pl_sg_context *context,
    pl_sg_surface_rgba8 *colour,
    pl_sg_depth_surface *depth,
    const pl_sg_texture_rgba8 *texture,
    const pl_sg_pipeline_state *state,
    const pl_sg_vertex_rgba vertices[3]) {
    double area;
    double min_x_d, min_y_d, max_x_d, max_y_d;
    uint32_t min_x, min_y, max_x, max_y;
    uint32_t x, y;
    uint64_t passed = 0u;
    size_t row_bytes;
    size_t required_bytes;
    uint64_t bytes_per_pixel = 4u;

    if (context == NULL || context->abi_version != PL_SG_ABI_VERSION ||
        context->struct_size != (uint32_t)sizeof(*context) ||
        context->memory_budget_bytes == 0u || state == NULL ||
        vertices == NULL || pl_sg_surface_validate(colour) != PL_SG_OK ||
        state->depth_test > 1u || state->depth_write > 1u ||
        state->blend > 1u || state->cull_backfaces > 1u ||
        state->scissor_enabled > 1u) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (state->scissor_enabled != 0u &&
        (state->scissor_width == 0u || state->scissor_height == 0u)) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (texture != NULL && pl_sg_texture_validate(texture) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    if ((state->depth_test != 0u || state->depth_write != 0u) &&
        (pl_sg_depth_surface_validate(depth) != PL_SG_OK ||
         depth->width != colour->width || depth->height != colour->height)) {
        return PL_SG_ERR_ARGUMENT;
    }
    for (x = 0u; x < 3u; ++x) {
        const pl_sg_vertex_rgba *v = &vertices[x];
        if (!isfinite(v->x) || !isfinite(v->y) || !isfinite(v->z) ||
            !isfinite(v->red) || !isfinite(v->green) ||
            !isfinite(v->blue) || !isfinite(v->alpha) ||
            !isfinite(v->u) || !isfinite(v->v) ||
            fabs((double)v->u) > 65536.0 ||
            fabs((double)v->v) > 65536.0 ||
            v->x < -131072.0f || v->x > 131072.0f ||
            v->y < -131072.0f || v->y > 131072.0f ||
            v->z < 0.0f || v->z > 1.0f) {
            return PL_SG_ERR_ARGUMENT;
        }
    }
    area = pl_sg_edge(vertices[0].x, vertices[0].y,
                      vertices[1].x, vertices[1].y,
                      vertices[2].x, vertices[2].y);
    if (fabs(area) < 1.0e-12) {
        return PL_SG_OK;
    }
    if (state->cull_backfaces != 0u && area <= 0.0) {
        return PL_SG_OK;
    }
    min_x_d = fmin(vertices[0].x, fmin(vertices[1].x, vertices[2].x));
    min_y_d = fmin(vertices[0].y, fmin(vertices[1].y, vertices[2].y));
    max_x_d = fmax(vertices[0].x, fmax(vertices[1].x, vertices[2].x));
    max_y_d = fmax(vertices[0].y, fmax(vertices[1].y, vertices[2].y));
    if (max_x_d < 0.0 || max_y_d < 0.0 ||
        min_x_d >= (double)colour->width ||
        min_y_d >= (double)colour->height) {
        return PL_SG_OK;
    }
    min_x = min_x_d <= 0.0 ? 0u : (uint32_t)floor(min_x_d);
    min_y = min_y_d <= 0.0 ? 0u : (uint32_t)floor(min_y_d);
    max_x = max_x_d >= (double)(colour->width - 1u)
        ? colour->width - 1u : (uint32_t)ceil(max_x_d);
    max_y = max_y_d >= (double)(colour->height - 1u)
        ? colour->height - 1u : (uint32_t)ceil(max_y_d);

    if (state->scissor_enabled != 0u) {
        const uint64_t scissor_right =
            (uint64_t)state->scissor_x + state->scissor_width;
        const uint64_t scissor_bottom =
            (uint64_t)state->scissor_y + state->scissor_height;
        uint32_t scissor_max_x;
        uint32_t scissor_max_y;
        if (state->scissor_x >= colour->width ||
            state->scissor_y >= colour->height) {
            return PL_SG_OK;
        }
        scissor_max_x = scissor_right > colour->width
            ? colour->width - 1u : (uint32_t)(scissor_right - 1u);
        scissor_max_y = scissor_bottom > colour->height
            ? colour->height - 1u : (uint32_t)(scissor_bottom - 1u);
        if (state->scissor_x > max_x || state->scissor_y > max_y ||
            scissor_max_x < min_x || scissor_max_y < min_y) {
            return PL_SG_OK;
        }
        if (state->scissor_x > min_x) {
            min_x = state->scissor_x;
        }
        if (state->scissor_y > min_y) {
            min_y = state->scissor_y;
        }
        if (scissor_max_x < max_x) {
            max_x = scissor_max_x;
        }
        if (scissor_max_y < max_y) {
            max_y = scissor_max_y;
        }
    }

    if (!pl_sg_pipeline_mul_size((size_t)(max_x - min_x + 1u), 4u, &row_bytes) ||
        !pl_sg_pipeline_mul_size(row_bytes, (size_t)(max_y - min_y + 1u),
                                 &required_bytes)) {
        return PL_SG_ERR_CAPACITY;
    }
    if (depth != NULL && (state->depth_test != 0u || state->depth_write != 0u)) {
        size_t depth_bytes;
        if (!pl_sg_pipeline_mul_size((size_t)(max_x - min_x + 1u),
                                     sizeof(float), &depth_bytes) ||
            !pl_sg_pipeline_mul_size(depth_bytes,
                                     (size_t)(max_y - min_y + 1u),
                                     &depth_bytes) ||
            depth_bytes > SIZE_MAX - required_bytes) {
            return PL_SG_ERR_CAPACITY;
        }
        required_bytes += depth_bytes;
        bytes_per_pixel += 4u;
    }
    if ((uint64_t)required_bytes > context->memory_budget_bytes) {
        return PL_SG_ERR_BUDGET;
    }

    for (y = min_y; y <= max_y; ++y) {
        uint8_t *colour_row = colour->pixels + (size_t)y * colour->stride_bytes;
        float *depth_row = depth != NULL && depth->values != NULL
            ? depth->values + (size_t)y * depth->stride_elements : NULL;
        for (x = min_x; x <= max_x; ++x) {
            const double px = (double)x + 0.5;
            const double py = (double)y + 0.5;
            const double w0 = pl_sg_edge(vertices[1].x, vertices[1].y,
                                         vertices[2].x, vertices[2].y, px, py) / area;
            const double w1 = pl_sg_edge(vertices[2].x, vertices[2].y,
                                         vertices[0].x, vertices[0].y, px, py) / area;
            const double w2 = 1.0 - w0 - w1;
            if (w0 < -1.0e-8 || w1 < -1.0e-8 || w2 < -1.0e-8) {
                continue;
            }
            {
                const float z = (float)(w0 * vertices[0].z +
                                        w1 * vertices[1].z +
                                        w2 * vertices[2].z);
                if (state->depth_test != 0u && depth_row[x] < z) {
                    continue;
                }
                {
                    float src_r = pl_sg_clamp01((float)(
                        w0 * vertices[0].red + w1 * vertices[1].red +
                        w2 * vertices[2].red));
                    float src_g = pl_sg_clamp01((float)(
                        w0 * vertices[0].green + w1 * vertices[1].green +
                        w2 * vertices[2].green));
                    float src_b = pl_sg_clamp01((float)(
                        w0 * vertices[0].blue + w1 * vertices[1].blue +
                        w2 * vertices[2].blue));
                    float src_a = pl_sg_clamp01((float)(
                        w0 * vertices[0].alpha + w1 * vertices[1].alpha +
                        w2 * vertices[2].alpha));
                    uint8_t *pixel = colour_row + (size_t)x * 4u;

                    if (texture != NULL) {
                        const float u = (float)(w0 * vertices[0].u +
                                                w1 * vertices[1].u +
                                                w2 * vertices[2].u);
                        const float v = (float)(w0 * vertices[0].v +
                                                w1 * vertices[1].v +
                                                w2 * vertices[2].v);
                        float texel[4];
                        pl_sg_texture_sample(texture, u, v, texel);
                        src_r = pl_sg_clamp01(src_r * texel[0]);
                        src_g = pl_sg_clamp01(src_g * texel[1]);
                        src_b = pl_sg_clamp01(src_b * texel[2]);
                        src_a = pl_sg_clamp01(src_a * texel[3]);
                    }

                    if (state->blend != 0u) {
                        const float dst_a = (float)pixel[3] / 255.0f;
                        const float dst_r = (float)pixel[0] / 255.0f;
                        const float dst_g = (float)pixel[1] / 255.0f;
                        const float dst_b = (float)pixel[2] / 255.0f;
                        const float out_a = src_a + dst_a * (1.0f - src_a);
                        float out_r = 0.0f;
                        float out_g = 0.0f;
                        float out_b = 0.0f;
                        if (out_a > 0.0f) {
                            out_r = (src_r * src_a +
                                     dst_r * dst_a * (1.0f - src_a)) / out_a;
                            out_g = (src_g * src_a +
                                     dst_g * dst_a * (1.0f - src_a)) / out_a;
                            out_b = (src_b * src_a +
                                     dst_b * dst_a * (1.0f - src_a)) / out_a;
                        }
                        pixel[0] = pl_sg_to_u8(out_r);
                        pixel[1] = pl_sg_to_u8(out_g);
                        pixel[2] = pl_sg_to_u8(out_b);
                        pixel[3] = pl_sg_to_u8(out_a);
                    } else {
                        pixel[0] = pl_sg_to_u8(src_r);
                        pixel[1] = pl_sg_to_u8(src_g);
                        pixel[2] = pl_sg_to_u8(src_b);
                        pixel[3] = pl_sg_to_u8(src_a);
                    }
                }
                if (state->depth_write != 0u) {
                    depth_row[x] = z;
                }
                passed += 1u;
            }
        }
    }

    pl_sg_pipeline_account(context, passed, passed * bytes_per_pixel);
    return PL_SG_OK;
}


pl_sg_status pl_sg_pipeline_draw_triangle_rgba8(
    pl_sg_context *context,
    pl_sg_surface_rgba8 *colour,
    pl_sg_depth_surface *depth,
    const pl_sg_pipeline_state *state,
    const pl_sg_vertex_rgba vertices[3]) {
    return pl_sg_pipeline_draw_triangle_textured_rgba8(
        context, colour, depth, NULL, state, vertices);
}
