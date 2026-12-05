#include <pytyliki/physics2d.h>

static int body_is_active(const pl_physics2d_body_t *body) {
    return (body->flags & PL_PHYSICS2D_BODY_ACTIVE) != 0u;
}

static int bodies_overlap(const pl_physics2d_body_t *first,
                          const pl_physics2d_body_t *second) {
    return first->min_x_q16 < second->max_x_q16 &&
           second->min_x_q16 < first->max_x_q16 &&
           first->min_y_q16 < second->max_y_q16 &&
           second->min_y_q16 < first->max_y_q16;
}

static int collision_filters_match(const pl_physics2d_body_t *first,
                                   const pl_physics2d_body_t *second) {
    return (first->collision_layer & second->collision_mask) != 0u &&
           (second->collision_layer & first->collision_mask) != 0u;
}

static pl_physics2d_status_t validate_bodies(
    const pl_physics2d_body_t *bodies,
    size_t body_count
) {
    size_t index;

    if (body_count > PL_PHYSICS2D_MAX_BODIES) {
        return PL_PHYSICS2D_OUT_OF_RANGE;
    }
    if (body_count != 0u && bodies == NULL) {
        return PL_PHYSICS2D_INVALID_ARGUMENT;
    }

    for (index = 0u; index < body_count; ++index) {
        const pl_physics2d_body_t *body = &bodies[index];

        if (body->entity_id == 0u || body->generation == 0u ||
            (body->flags & ~PL_PHYSICS2D_BODY_ACTIVE) != 0u) {
            return PL_PHYSICS2D_INVALID_ARGUMENT;
        }
        if (index != 0u && bodies[index - 1u].entity_id >= body->entity_id) {
            return PL_PHYSICS2D_INVALID_ARGUMENT;
        }
        if (body_is_active(body) &&
            (body->min_x_q16 >= body->max_x_q16 ||
             body->min_y_q16 >= body->max_y_q16)) {
            return PL_PHYSICS2D_INVALID_ARGUMENT;
        }
    }

    return PL_PHYSICS2D_OK;
}

pl_physics2d_status_t pl_physics2d_broadphase_aabb(
    const pl_physics2d_body_t *bodies,
    size_t body_count,
    pl_physics2d_pair_t *pairs,
    size_t pair_capacity,
    size_t *pair_count_out
) {
    size_t required = 0u;
    size_t first_index;
    pl_physics2d_status_t status;

    if (pair_count_out == NULL || (pairs == NULL && pair_capacity != 0u)) {
        return PL_PHYSICS2D_INVALID_ARGUMENT;
    }
    *pair_count_out = 0u;

    status = validate_bodies(bodies, body_count);
    if (status != PL_PHYSICS2D_OK) {
        return status;
    }

    for (first_index = 0u; first_index < body_count; ++first_index) {
        const pl_physics2d_body_t *first = &bodies[first_index];
        size_t second_index;

        if (!body_is_active(first)) {
            continue;
        }
        for (second_index = first_index + 1u;
             second_index < body_count; ++second_index) {
            const pl_physics2d_body_t *second = &bodies[second_index];
            if (body_is_active(second) &&
                collision_filters_match(first, second) &&
                bodies_overlap(first, second)) {
                ++required;
            }
        }
    }

    *pair_count_out = required;
    if (pair_capacity < required) {
        return PL_PHYSICS2D_BUFFER_TOO_SMALL;
    }

    required = 0u;
    for (first_index = 0u; first_index < body_count; ++first_index) {
        const pl_physics2d_body_t *first = &bodies[first_index];
        size_t second_index;

        if (!body_is_active(first)) {
            continue;
        }
        for (second_index = first_index + 1u;
             second_index < body_count; ++second_index) {
            const pl_physics2d_body_t *second = &bodies[second_index];
            if (body_is_active(second) &&
                collision_filters_match(first, second) &&
                bodies_overlap(first, second)) {
                pairs[required].first.entity_id = first->entity_id;
                pairs[required].first.generation = first->generation;
                pairs[required].second.entity_id = second->entity_id;
                pairs[required].second.generation = second->generation;
                ++required;
            }
        }
    }

    return PL_PHYSICS2D_OK;
}

const char *pl_physics2d_status_string(pl_physics2d_status_t status) {
    switch (status) {
    case PL_PHYSICS2D_OK:
        return "success";
    case PL_PHYSICS2D_INVALID_ARGUMENT:
        return "invalid argument";
    case PL_PHYSICS2D_OUT_OF_RANGE:
        return "body count exceeds the configured limit";
    case PL_PHYSICS2D_BUFFER_TOO_SMALL:
        return "pair output buffer is too small";
    default:
        return "unknown physics2d status";
    }
}
