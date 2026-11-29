#include "workframe.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define KIND(name, label_text, role_text) \
    { "workframe." name ".v1", label_text, role_text }

static const pl_workframe_kind kinds[] = {
    KIND("frame", "фрейм", "frame"),
    KIND("frame-package", "фреймпакет", "package"),
    KIND("framework-environment", "фреймворк-среда", "environment"),
    KIND("work", "ворк", "work"),
    KIND("frame-contour", "фреймконтур", "boundary"),
    KIND("workframe-core", "воркфрейм-ядро", "core"),
    KIND("framework", "фреймворк", "framework"),
    KIND("frame-structure", "фреймструктура", "structure"),
    KIND("workframe-mesh", "воркфрейм-сетка", "mesh"),
    KIND("workframe", "воркфрейм", "instance"),
    KIND("workline", "ворклайн", "line"),
    KIND("workframe-stream", "воркфрейм-поток", "stream"),
    KIND("mega-frame", "мегафрейм", "composite"),
    KIND("work-stream", "воркпоток", "demand-stream"),
    KIND("workframe-chain", "воркфрейм-цепь", "chain"),
    KIND("multi-frame", "мультифрейм", "multiplex"),
    KIND("work-chain", "воркцепь", "dependency-chain"),
    KIND("workframe-layer", "воркфрейм-слой", "layer"),
    KIND("meta-frame", "метафрейм", "template"),
    KIND("work-mesh", "ворксетка", "mesh"),
    KIND("workframe-module", "воркфрейм-модуль", "module"),
    KIND("hyper-frame", "гиперфрейм", "hierarchy"),
    KIND("work-core", "воркядро", "runtime-core"),
    KIND("workframe-system", "воркфрейм-система", "system"),
    KIND("super-frame", "суперфрейм", "policy"),
    KIND("work-layer", "воркслой", "layer"),
    KIND("workframe-environment", "воркфрейм-среда", "environment"),
    KIND("ultra-frame", "ультрафрейм", "meta-generator"),
    KIND("work-node", "воркузел", "node"),
    KIND("frameworking", "фреймворкинг", "orchestrator"),
    KIND("frame-line", "фреймлайн", "pipeline"),
    KIND("work-block", "воркблок", "block"),
    KIND("workframing", "воркфрейминг", "builder"),
    KIND("frame-stream", "фреймпоток", "stream"),
    KIND("work-package", "воркпакет", "package"),
    KIND("meta-framework", "метафреймворк", "meta-framework"),
    KIND("frame-chain", "фреймцепь", "chain"),
    KIND("work-contour", "воркконтур", "boundary"),
    KIND("hyper-framework", "гиперфреймворк", "composition"),
    KIND("frame-mesh", "фреймсетка", "mesh"),
    KIND("work-structure", "воркструктура", "structure"),
    KIND("multi-framework", "мультифреймворк", "multi-framework"),
    KIND("frame-core", "фреймядро", "core"),
    KIND("framework-core", "фреймворк-ядро", "core"),
    KIND("super-framework", "суперфреймворк", "super-framework"),
    KIND("frame-layer", "фреймслой", "layer"),
    KIND("framework-mesh", "фреймворк-сетка", "mesh"),
    KIND("trans-frame", "трансфрейм", "transform"),
    KIND("frame-node", "фреймузел", "node"),
    KIND("framework-stream", "фреймворк-поток", "stream"),
    KIND("inter-frame", "интерфрейм", "bridge"),
    KIND("frame-block", "фреймблок", "block"),
    KIND("framework-chain", "фреймворк-цепь", "chain"),
    KIND("cross-frame", "кроссфрейм", "bridge"),
    KIND("frame-package-reuse", "фреймпакет", "package-reuse"),
    KIND("framework-layer", "фреймворк-слой", "layer"),
    KIND("frame-link", "фреймолинк", "link"),
    KIND("frame-matrix", "фреймоматрица", "matrix"),
    KIND("framework-module", "фреймворк-модуль", "module"),
    KIND("work-system", "воркосистема", "system")
};

static int fail(pl_workframe_error *error, size_t index, const char *message) {
    if (error != NULL) {
        (void)snprintf(error->message, sizeof(error->message), "%s", message);
        error->index = index;
    }
    return 0;
}

static void clear_error(pl_workframe_error *error) {
    if (error != NULL) {
        error->message[0] = '\0';
        error->index = 0u;
    }
}

static int valid_template_id(const char *value) {
    size_t index;
    size_t length;
    if (value == NULL) return 0;
    length = strlen(value);
    if (length == 0u || length >= 64u) return 0;
    for (index = 0u; index < length; ++index) {
        unsigned char c = (unsigned char)value[index];
        if (!((c >= (unsigned char)'a' && c <= (unsigned char)'z') ||
              (c >= (unsigned char)'A' && c <= (unsigned char)'Z') ||
              (c >= (unsigned char)'0' && c <= (unsigned char)'9') ||
              c == (unsigned char)'_' || c == (unsigned char)'-' ||
              c == (unsigned char)'.')) return 0;
    }
    return 1;
}

static int copy_text(char *destination, size_t capacity, const char *source) {
    size_t length;
    if (destination == NULL || source == NULL) return 0;
    length = strlen(source);
    if (length >= capacity) return 0;
    memcpy(destination, source, length + 1u);
    return 1;
}

const pl_workframe_kind *pl_workframe_catalog(size_t *count) {
    if (count != NULL) *count = sizeof(kinds) / sizeof(kinds[0]);
    return kinds;
}

const pl_workframe_kind *pl_workframe_find(const char *name) {
    size_t index;
    if (name == NULL || name[0] == '\0') return NULL;
    for (index = 0u; index < sizeof(kinds) / sizeof(kinds[0]); ++index) {
        if (strcmp(kinds[index].id, name) == 0 ||
            strcmp(kinds[index].label, name) == 0) return &kinds[index];
    }
    return NULL;
}

static int validate_specs(const pl_workframe_spec *specs,
                          size_t spec_count,
                          pl_workframe_error *error) {
    size_t index;
    if (specs == NULL || spec_count == 0u || spec_count > PL_WORKFRAME_MAX_SPECS)
        return fail(error, 0u, "spec count is outside the supported range");

    for (index = 0u; index < spec_count; ++index) {
        size_t previous;
        const pl_workframe_spec *spec = &specs[index];
        if (!valid_template_id(spec->template_id))
            return fail(error, index, "template id must be a short ASCII identifier");
        if (pl_workframe_find(spec->kind) == NULL)
            return fail(error, index, "unknown workframe kind");
        if (spec->min_instances == 0u ||
            spec->max_instances < spec->min_instances ||
            spec->max_instances > PL_WORKFRAME_MAX_REPLICAS_PER_SPEC)
            return fail(error, index, "invalid replica bounds");
        if (spec->target_load_bps == 0u ||
            spec->target_load_bps > PL_WORKFRAME_MAX_LOAD_BPS)
            return fail(error, index, "target load must be in basis points from 1 to 10000");
        for (previous = 0u; previous < index; ++previous) {
            if (strcmp(spec->template_id, specs[previous].template_id) == 0)
                return fail(error, index, "duplicate template id");
        }
    }
    return 1;
}

static int append_instances(const pl_workframe_spec *specs,
                            size_t spec_count,
                            const size_t *counts,
                            pl_workframe_plan *plan,
                            pl_workframe_error *error) {
    size_t index;
    for (index = 0u; index < spec_count; ++index) {
        size_t replica;
        const pl_workframe_kind *kind = pl_workframe_find(specs[index].kind);
        for (replica = 0u; replica < counts[index]; ++replica) {
            pl_workframe_instance *instance;
            if (plan->length >= plan->capacity)
                return fail(error, index, "plan output capacity is too small");
            instance = &plan->items[plan->length++];
            if (!copy_text(instance->template_id, sizeof(instance->template_id),
                           specs[index].template_id) ||
                !copy_text(instance->kind_id, sizeof(instance->kind_id), kind->id))
                return fail(error, index, "instance identifier exceeds the output field");
            instance->replica_index = replica;
        }
    }
    return 1;
}

int pl_workframe_autocreate(const pl_workframe_spec *specs,
                            size_t spec_count,
                            size_t budget,
                            pl_workframe_plan *plan,
                            pl_workframe_error *error) {
    size_t counts[PL_WORKFRAME_MAX_SPECS];
    size_t total = 0u;
    size_t index;

    clear_error(error);
    if (plan == NULL) return fail(error, 0u, "plan output is required");
    plan->length = 0u;
    if (plan->items == NULL) return fail(error, 0u, "caller-owned plan storage is required");
    if (budget == 0u || budget > PL_WORKFRAME_MAX_NODES)
        return fail(error, 0u, "node budget is outside the supported range");
    if (!validate_specs(specs, spec_count, error)) return 0;

    for (index = 0u; index < spec_count; ++index) {
        counts[index] = specs[index].min_instances;
        if (counts[index] > budget - total)
            return fail(error, index, "minimum graph exceeds the node budget");
        total += counts[index];
    }
    if (total > plan->capacity)
        return fail(error, 0u, "plan output capacity is too small");
    return append_instances(specs, spec_count, counts, plan, error);
}

int pl_workframe_next_instances(size_t current,
                                unsigned observed_load_bps,
                                unsigned target_load_bps,
                                size_t minimum,
                                size_t maximum,
                                size_t max_step,
                                size_t *desired,
                                pl_workframe_error *error) {
    size_t next;
    clear_error(error);
    if (desired == NULL) return fail(error, 0u, "desired replica output is required");
    if (minimum == 0u || maximum < minimum ||
        maximum > PL_WORKFRAME_MAX_REPLICAS_PER_SPEC ||
        current < minimum || current > maximum || max_step == 0u)
        return fail(error, 0u, "invalid current replica count or scaling bounds");
    if (observed_load_bps > PL_WORKFRAME_MAX_LOAD_BPS ||
        target_load_bps == 0u || target_load_bps > PL_WORKFRAME_MAX_LOAD_BPS)
        return fail(error, 0u, "load values must be in basis points from 0 to 10000");

    next = current;
    if ((uint64_t)observed_load_bps * 100u >=
        (uint64_t)target_load_bps * 120u) {
        size_t available = maximum - current;
        size_t delta = max_step < available ? max_step : available;
        next = current + delta;
    } else if ((uint64_t)observed_load_bps * 100u <=
               (uint64_t)target_load_bps * 60u) {
        size_t available = current - minimum;
        size_t delta = max_step < available ? max_step : available;
        next = current - delta;
    }
    *desired = next;
    return 1;
}

int pl_workframe_autoscale(const pl_workframe_spec *specs,
                           const unsigned *observed_loads_bps,
                           size_t spec_count,
                           size_t budget,
                           size_t max_step,
                           pl_workframe_plan *plan,
                           pl_workframe_error *error) {
    size_t desired[PL_WORKFRAME_MAX_SPECS];
    size_t total = 0u;
    size_t index;

    clear_error(error);
    if (plan == NULL) return fail(error, 0u, "plan output is required");
    plan->length = 0u;
    if (plan->items == NULL) return fail(error, 0u, "caller-owned plan storage is required");
    if (observed_loads_bps == NULL) return fail(error, 0u, "load observations are required");
    if (budget == 0u || budget > PL_WORKFRAME_MAX_NODES)
        return fail(error, 0u, "node budget is outside the supported range");
    if (!validate_specs(specs, spec_count, error)) return 0;
    if (max_step == 0u) return fail(error, 0u, "scale step must be positive");

    for (index = 0u; index < spec_count; ++index) {
        if (specs[index].current_instances < specs[index].min_instances ||
            specs[index].current_instances > specs[index].max_instances)
            return fail(error, index, "current replicas are outside declared bounds");
        if (!pl_workframe_next_instances(specs[index].current_instances,
                                         observed_loads_bps[index],
                                         specs[index].target_load_bps,
                                         specs[index].min_instances,
                                         specs[index].max_instances,
                                         max_step,
                                         &desired[index],
                                         error)) {
            if (error != NULL) error->index = index;
            return 0;
        }
        if (desired[index] > budget - total)
            return fail(error, index, "scaled graph exceeds the node budget");
        total += desired[index];
    }
    if (total > plan->capacity)
        return fail(error, 0u, "plan output capacity is too small");
    return append_instances(specs, spec_count, desired, plan, error);
}
