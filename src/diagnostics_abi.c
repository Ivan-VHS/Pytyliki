#include "interop.h"
#include "metric_geometry.h"

#include <float.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <math.h>

typedef struct {
    int32_t code;
    uint32_t severity;
    const char *message;
} diagnostic_entry;

static const diagnostic_entry DIAGNOSTICS[] = {
    {PYTYLIKI_DIAG_INVALID_ARGUMENT, PYTYLIKI_DIAG_SEVERITY_ERROR,
     "Invalid argument"},
    {PYTYLIKI_DIAG_UNSUPPORTED_ABI, PYTYLIKI_DIAG_SEVERITY_ERROR,
     "Unsupported ABI version"},
    {PYTYLIKI_DIAG_BUFFER_TOO_SMALL, PYTYLIKI_DIAG_SEVERITY_ERROR,
     "Output buffer is too small"},
    {PYTYLIKI_DIAG_NOT_FOUND, PYTYLIKI_DIAG_SEVERITY_WARNING,
     "Requested item was not found"},
    {PYTYLIKI_DIAG_INTERNAL, PYTYLIKI_DIAG_SEVERITY_FATAL,
     "Internal diagnostic"}
};


static void write_diagnostic(
    pytyliki_diagnostic_v1 *out,
    int32_t code,
    uint32_t severity,
    uint64_t detail,
    const char *message
) {
    size_t length = strlen(message) + 1u;
    memset(out, 0, sizeof(*out));
    out->struct_size = PYTYLIKI_DIAGNOSTIC_V1_SIZE;
    out->abi_version = PYTYLIKI_DIAGNOSTICS_ABI_VERSION;
    out->code = code;
    out->severity = severity;
    out->source_offset = PYTYLIKI_DIAGNOSTIC_NO_SOURCE;
    out->source_length = 0u;
    out->detail = detail;
    out->message_size = (uint32_t)length;
    memcpy(out->message, message, length);
}

int32_t PYTYLIKI_FFI_CALL pytyliki_v1_diagnostic_init(
    uint32_t out_size,
    pytyliki_diagnostic_v1 *out
) {
    if (out == NULL) return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (out_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    write_diagnostic(out, PYTYLIKI_DIAG_OK, PYTYLIKI_DIAG_SEVERITY_INFO,
                     0u, "ok");
    return PYTYLIKI_ABI_OK;
}

int32_t PYTYLIKI_FFI_CALL pytyliki_v1_distance_f64_ex(
    const double *left,
    const double *right,
    uint64_t count,
    double *out,
    uint32_t diagnostic_buffer_size,
    pytyliki_diagnostic_v1 *diagnostic
) {
    double distance = 0.0;
    uint64_t index;

    if (diagnostic == NULL || out == NULL)
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (diagnostic_buffer_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    if (diagnostic->struct_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    if (diagnostic->struct_size > PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (diagnostic->abi_version != PYTYLIKI_DIAGNOSTICS_ABI_VERSION)
        return PYTYLIKI_ABI_UNSUPPORTED_ABI;

    if (left == NULL || right == NULL) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_INVALID_ARGUMENT,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, 0u,
                         "input buffers must not be null");
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    }
    if (count == 0u) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_INVALID_ARGUMENT,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, 0u,
                         "count must be nonzero");
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    }
    if (count > UINT64_C(4096)) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_LIMIT_EXCEEDED,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, UINT64_C(4096),
                         "count exceeds the supported limit");
        return PYTYLIKI_ABI_LIMIT_EXCEEDED;
    }

    for (index = 0u; index < count; ++index) {
        double difference;
        if (!isfinite(left[index]) || !isfinite(right[index])) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NON_FINITE_INPUT,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, index,
                             "input contains a non-finite value");
            return PYTYLIKI_ABI_NON_FINITE_INPUT;
        }
        difference = left[index] - right[index];
        if (!isfinite(difference)) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NUMERIC_OVERFLOW,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, index,
                             "distance calculation overflowed");
            return PYTYLIKI_ABI_NUMERIC_OVERFLOW;
        }
        distance = hypot(distance, difference);
        if (!isfinite(distance)) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NUMERIC_OVERFLOW,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, index,
                             "distance calculation overflowed");
            return PYTYLIKI_ABI_NUMERIC_OVERFLOW;
        }
    }

    *out = distance;
    write_diagnostic(diagnostic, PYTYLIKI_DIAG_OK, PYTYLIKI_DIAG_SEVERITY_INFO,
                     count, "ok");
    return PYTYLIKI_ABI_OK;
}

static const diagnostic_entry *find_diagnostic(int32_t code) {
    size_t index;
    for (index = 0u; index < sizeof(DIAGNOSTICS) / sizeof(DIAGNOSTICS[0]); ++index) {
        if (DIAGNOSTICS[index].code == code) {
            return &DIAGNOSTICS[index];
        }
    }
    return NULL;
}

uint32_t PYTYLIKI_FFI_CALL pytyliki_diagnostics_abi_version(void) {
    return PYTYLIKI_DIAGNOSTICS_ABI_VERSION;
}


PYTYLIKI_FFI_API int32_t PYTYLIKI_FFI_CALL pytyliki_v1_diagnostic_describe(
    int32_t diagnostic_code,
    uint32_t requested_abi_version,
    uint32_t out_size,
    pytyliki_diagnostic_v1 *out
) {
    const diagnostic_entry *entry;
    size_t message_length;

    if (out == NULL) {
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    }
    if (requested_abi_version != PYTYLIKI_DIAGNOSTICS_ABI_VERSION) {
        return PYTYLIKI_ABI_UNSUPPORTED_ABI;
    }
    if (out_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE) {
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    }

    entry = find_diagnostic(diagnostic_code);
    if (entry == NULL) {
        return PYTYLIKI_ABI_NOT_FOUND;
    }

    message_length = strlen(entry->message) + 1u;
    if (message_length > PYTYLIKI_DIAGNOSTIC_MESSAGE_CAP) {
        return PYTYLIKI_ABI_NOT_FOUND;
    }

    memset(out, 0, sizeof(*out));
    out->struct_size = PYTYLIKI_DIAGNOSTIC_V1_SIZE;
    out->abi_version = PYTYLIKI_DIAGNOSTICS_ABI_VERSION;
    out->code = entry->code;
    out->severity = entry->severity;
    out->source_offset = 0u;
    out->source_length = 0u;
    out->message_size = (uint32_t)message_length;
    memcpy(out->message, entry->message, message_length);
    return PYTYLIKI_ABI_OK;
}


static void write_diagnostic(pytyliki_diagnostic_v1 *out,
                             int32_t code,
                             uint32_t severity,
                             uint64_t detail,
                             const char *message) {
    size_t length;
    if (out == NULL || message == NULL) return;
    length = strlen(message) + 1u;
    if (length > PYTYLIKI_DIAGNOSTIC_MESSAGE_CAP)
        length = PYTYLIKI_DIAGNOSTIC_MESSAGE_CAP;
    out->code = code;
    out->severity = severity;
    out->source_offset = PYTYLIKI_DIAGNOSTIC_NO_SOURCE;
    out->source_length = 0u;
    out->detail = detail;
    out->reserved = 0u;
    memset(out->message, 0, sizeof(out->message));
    memcpy(out->message, message, length - 1u);
    out->message[length - 1u] = '\0';
    out->message_size = (uint32_t)length;
}

static int32_t validate_diagnostic_record(uint32_t buffer_size,
                                          const pytyliki_diagnostic_v1 *out) {
    if (out == NULL) return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (buffer_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    if (out->struct_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    if (out->struct_size > PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (out->abi_version != PYTYLIKI_DIAGNOSTICS_ABI_VERSION)
        return PYTYLIKI_ABI_UNSUPPORTED_ABI;
    return PYTYLIKI_ABI_OK;
}

int32_t PYTYLIKI_FFI_CALL pytyliki_v1_diagnostic_init(
    uint32_t out_size,
    pytyliki_diagnostic_v1 *out) {
    if (out == NULL) return PYTYLIKI_ABI_INVALID_ARGUMENT;
    if (out_size < PYTYLIKI_DIAGNOSTIC_V1_SIZE)
        return PYTYLIKI_ABI_BUFFER_TOO_SMALL;
    memset(out, 0, sizeof(*out));
    out->struct_size = PYTYLIKI_DIAGNOSTIC_V1_SIZE;
    out->abi_version = PYTYLIKI_DIAGNOSTICS_ABI_VERSION;
    out->code = PYTYLIKI_DIAG_OK;
    out->severity = PYTYLIKI_DIAG_SEVERITY_INFO;
    out->source_offset = PYTYLIKI_DIAGNOSTIC_NO_SOURCE;
    out->message_size = 1u;
    out->message[0] = '\0';
    return PYTYLIKI_ABI_OK;
}

int32_t PYTYLIKI_FFI_CALL pytyliki_v1_distance_f64_ex(
    const double *left,
    const double *right,
    uint64_t count,
    double *out,
    uint32_t diagnostic_buffer_size,
    pytyliki_diagnostic_v1 *diagnostic) {
    int32_t validation = validate_diagnostic_record(
        diagnostic_buffer_size, diagnostic);
    long double scale = 0.0L;
    long double sum = 1.0L;
    uint64_t index;

    if (validation != PYTYLIKI_ABI_OK) return validation;
    if (left == NULL || right == NULL || out == NULL) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_INVALID_ARGUMENT,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, 0u,
                         "input pointers are required");
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    }
    if (count == 0u) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_INVALID_ARGUMENT,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, 0u,
                         "a nonzero count is required");
        return PYTYLIKI_ABI_INVALID_ARGUMENT;
    }
    if (count > UINT64_C(4096)) {
        write_diagnostic(diagnostic, PYTYLIKI_DIAG_LIMIT_EXCEEDED,
                         PYTYLIKI_DIAG_SEVERITY_ERROR, UINT64_C(4096),
                         "element count exceeds the 4096 element limit");
        return PYTYLIKI_ABI_LIMIT_EXCEEDED;
    }

    for (index = 0u; index < count; ++index) {
        long double delta;
        long double magnitude;
        if (!isfinite(left[index]) || !isfinite(right[index])) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NON_FINITE_INPUT,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, index,
                             "input contains a non-finite value");
            return PYTYLIKI_ABI_NON_FINITE_INPUT;
        }
        delta = (long double)left[index] - (long double)right[index];
        if (!isfinite(delta)) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NUMERIC_OVERFLOW,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, index,
                             "distance calculation overflowed");
            return PYTYLIKI_ABI_NUMERIC_OVERFLOW;
        }
        magnitude = fabsl(delta);
        if (magnitude == 0.0L) continue;
        if (scale < magnitude) {
            const long double ratio = scale / magnitude;
            sum = 1.0L + sum * ratio * ratio;
            scale = magnitude;
        } else {
            const long double ratio = magnitude / scale;
            sum += ratio * ratio;
        }
    }

    if (scale == 0.0L) {
        *out = 0.0;
    } else {
        const long double distance = scale * sqrtl(sum);
        if (!isfinite(distance) || distance > (long double)DBL_MAX) {
            write_diagnostic(diagnostic, PYTYLIKI_DIAG_NUMERIC_OVERFLOW,
                             PYTYLIKI_DIAG_SEVERITY_ERROR, count,
                             "distance result exceeds float64 range");
            return PYTYLIKI_ABI_NUMERIC_OVERFLOW;
        }
        *out = (double)distance;
    }

    write_diagnostic(diagnostic, PYTYLIKI_DIAG_OK,
                     PYTYLIKI_DIAG_SEVERITY_INFO, count, "ok");
    return PYTYLIKI_ABI_OK;
}
