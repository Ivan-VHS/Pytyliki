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

pl_sg_status pl_sg_pipeline_draw_triangle_rgba8(
    pl_sg_context *context,
    pl_sg_surface_rgba8 *colour,
    pl_sg_depth_surface *depth,
    const pl_sg_pipeline_state *state,
    const pl_sg_vertex_rgba vertices[3]) {
    double area;
    double min_x_d, min_y_d, max_x_d, max_y_d;
    uint32_t min_x, min_y, max_x, max_y;
    uint32_t x, y;
    uint64_t passed = 0u;
    size_t row_bytes;
    size_t required_bytes;

    if (context == NULL || context->abi_version != PL_SG_ABI_VERSION ||
        context->struct_size != (uint32_t)sizeof(*context) ||
        context->memory_budget_bytes == 0u || state == NULL ||
        vertices == NULL || pl_sg_surface_validate(colour) != PL_SG_OK ||
        state->depth_test > 1u || state->depth_write > 1u ||
        state->blend > 1u || state->cull_backfaces > 1u) {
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
                    const float src_r = pl_sg_clamp01((float)(
                        w0 * vertices[0].red + w1 * vertices[1].red +
                        w2 * vertices[2].red));
                    const float src_g = pl_sg_clamp01((float)(
                        w0 * vertices[0].green + w1 * vertices[1].green +
                        w2 * vertices[2].green));
                    const float src_b = pl_sg_clamp01((float)(
                        w0 * vertices[0].blue + w1 * vertices[1].blue +
                        w2 * vertices[2].blue));
                    const float src_a = pl_sg_clamp01((float)(
                        w0 * vertices[0].alpha + w1 * vertices[1].alpha +
                        w2 * vertices[2].alpha));
                    uint8_t *pixel = colour_row + (size_t)x * 4u;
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

    pl_sg_pipeline_account(context, passed, passed * 8u);
    return PL_SG_OK;
}
