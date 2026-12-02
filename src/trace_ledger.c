#include "trace_ledger.h"

#include <string.h>

static int same_identity(const pl_trace_record *left, const pl_trace_record *right) {
    return strcmp(left->metric_key, right->metric_key) == 0 &&
        strcmp(left->unit, right->unit) == 0 &&
        strcmp(left->context_key, right->context_key) == 0 &&
        strcmp(left->source_sha256, right->source_sha256) == 0 &&
        left->window_start_epoch == right->window_start_epoch &&
        left->window_end_epoch == right->window_end_epoch &&
        left->quality == right->quality;
}

pl_trace_ledger_status pl_trace_ledger_init(
    pl_trace_ledger *ledger,
    pl_trace_ledger_entry *storage,
    size_t capacity
) {
    if (ledger == NULL || storage == NULL || capacity == 0u ||
        capacity > PL_TRACE_LEDGER_MAX_RECORDS) return PL_TRACE_LEDGER_INVALID_ARGUMENT;
    ledger->entries = storage;
    ledger->length = 0u;
    ledger->capacity = capacity;
    ledger->next_sequence = 1u;
    return PL_TRACE_LEDGER_OK;
}

pl_trace_ledger_status pl_trace_ledger_append(
    pl_trace_ledger *ledger,
    const pl_trace_record *record,
    uint64_t *assigned_sequence
) {
    size_t index;
    pl_trace_ledger_entry *entry;
    if (assigned_sequence != NULL) *assigned_sequence = 0u;
    if (ledger == NULL || ledger->entries == NULL || ledger->capacity == 0u ||
        ledger->capacity > PL_TRACE_LEDGER_MAX_RECORDS ||
        ledger->length > ledger->capacity || ledger->next_sequence == 0u) {
        return PL_TRACE_LEDGER_INVALID_ARGUMENT;
    }
    if (pl_trace_validate(record) != 0) return PL_TRACE_LEDGER_INVALID_RECORD;
    for (index = 0u; index < ledger->length; ++index) {
        const pl_trace_record *existing = &ledger->entries[index].measurement;
        if (same_identity(existing, record)) {
            if (existing->value == record->value &&
                existing->absolute_uncertainty == record->absolute_uncertainty &&
                existing->sample_count == record->sample_count) {
                return PL_TRACE_LEDGER_DUPLICATE;
            }
            return PL_TRACE_LEDGER_CONFLICT;
        }
    }
    if (ledger->length == ledger->capacity || ledger->next_sequence == UINT64_MAX)
        return PL_TRACE_LEDGER_LIMIT;
    entry = &ledger->entries[ledger->length];
    entry->sequence = ledger->next_sequence;
    entry->measurement = *record;
    if (assigned_sequence != NULL) *assigned_sequence = entry->sequence;
    ++ledger->length;
    ++ledger->next_sequence;
    return PL_TRACE_LEDGER_OK;
}

pl_trace_ledger_status pl_trace_ledger_read(
    const pl_trace_ledger *ledger,
    size_t index,
    pl_trace_ledger_entry *out_entry
) {
    if (ledger == NULL || ledger->entries == NULL || out_entry == NULL ||
        ledger->length > ledger->capacity || ledger->capacity > PL_TRACE_LEDGER_MAX_RECORDS) {
        return PL_TRACE_LEDGER_INVALID_ARGUMENT;
    }
    if (index >= ledger->length) return PL_TRACE_LEDGER_NOT_FOUND;
    *out_entry = ledger->entries[index];
    return PL_TRACE_LEDGER_OK;
}

int pl_trace_ledger_compare_latest(
    const pl_trace_ledger *ledger,
    const char *metric_key,
    const char *context_key,
    pl_trace_comparison *out_comparison
) {
    const pl_trace_record *latest = NULL;
    const pl_trace_record *previous = NULL;
    size_t index;
    if (ledger == NULL || ledger->entries == NULL || metric_key == NULL ||
        context_key == NULL || out_comparison == NULL ||
        ledger->length > ledger->capacity || ledger->capacity > PL_TRACE_LEDGER_MAX_RECORDS ||
        metric_key[0] == '\0' || context_key[0] == '\0') return -1;

    for (index = ledger->length; index > 0u; --index) {
        const pl_trace_record *record = &ledger->entries[index - 1u].measurement;
        if (strcmp(record->metric_key, metric_key) == 0 &&
            strcmp(record->context_key, context_key) == 0) {
            if (latest == NULL) latest = record;
            else { previous = record; break; }
        }
    }
    if (latest == NULL || previous == NULL) return 0;
    return pl_trace_compare(previous, latest, out_comparison);
}

const char *pl_trace_ledger_status_name(pl_trace_ledger_status status) {
    switch (status) {
        case PL_TRACE_LEDGER_OK: return "ok";
        case PL_TRACE_LEDGER_INVALID_ARGUMENT: return "invalid argument";
        case PL_TRACE_LEDGER_INVALID_RECORD: return "invalid trace record";
        case PL_TRACE_LEDGER_DUPLICATE: return "duplicate trace record";
        case PL_TRACE_LEDGER_CONFLICT: return "conflicting trace record identity";
        case PL_TRACE_LEDGER_LIMIT: return "trace ledger limit reached";
        case PL_TRACE_LEDGER_NOT_FOUND: return "trace record not found";
        default: return "unknown trace ledger status";
    }
}
