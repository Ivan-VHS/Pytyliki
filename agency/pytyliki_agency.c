#include "pytyliki_agency.h"

#include <stdio.h>
#include <string.h>

static bool text_copy(char *dst, size_t cap, const char *src) {
    size_t n;
    if (dst == NULL || src == NULL || cap == 0u) return false;
    n = strlen(src);
    if (n == 0u || n >= cap) return false;
    if (strpbrk(src, "\"\\\r\n") != NULL) return false;
    memcpy(dst, src, n + 1u);
    return true;
}

static uint64_t current_revision(const pya_context *ctx) {
    return (ctx == NULL || ctx->history_count == 0u) ? 0u :
           ctx->history[ctx->history_count - 1u].revision;
}

static pya_status append_snapshot(pya_context *ctx, const void *state, size_t size,
                                  const char *actor, const char *reason) {
    pya_snapshot *row;
    if (ctx == NULL || (state == NULL && size != 0u) || size > PYA_STATE_MAX ||
        !text_copy((char[PYA_TEXT_MAX]){0}, PYA_TEXT_MAX, actor) ||
        !text_copy((char[PYA_TEXT_MAX]){0}, PYA_TEXT_MAX, reason)) return PYA_INVALID;
    if (ctx->history_count >= PYA_HISTORY_MAX) return PYA_CAPACITY;
    row = &ctx->history[ctx->history_count];
    memset(row, 0, sizeof(*row));
    row->revision = current_revision(ctx) + 1u;
    (void)text_copy(row->actor, sizeof(row->actor), actor);
    (void)text_copy(row->reason, sizeof(row->reason), reason);
    row->size = size;
    if (size != 0u) memcpy(row->state, state, size);
    ctx->history_count++;
    return PYA_OK;
}

void pya_init(pya_context *ctx, const void *initial, size_t size) {
    if (ctx == NULL) return;
    memset(ctx, 0, sizeof(*ctx));
    if ((initial != NULL || size == 0u) && size <= PYA_STATE_MAX) {
        pya_snapshot *row = &ctx->history[0];
        row->revision = 0u;
        (void)text_copy(row->actor, sizeof(row->actor), "system");
        (void)text_copy(row->reason, sizeof(row->reason), "initial");
        row->size = size;
        if (size != 0u) memcpy(row->state, initial, size);
        ctx->history_count = 1u;
    }
}

pya_status pya_commit(pya_context *ctx, const void *state, size_t size,
                      const char *actor, const char *reason, uint64_t expected_revision) {
    if (ctx == NULL || ctx->history_count == 0u) return PYA_INVALID;
    if (expected_revision != UINT64_MAX && expected_revision != current_revision(ctx)) return PYA_STALE;
    return append_snapshot(ctx, state, size, actor, reason);
}

pya_status pya_preview(pya_context *ctx, const void *state, size_t size) {
    if (ctx == NULL || ctx->history_count == 0u || (state == NULL && size != 0u) ||
        size > PYA_STATE_MAX) return PYA_INVALID;
    if (size != 0u) memcpy(ctx->preview, state, size);
    ctx->preview_size = size;
    ctx->preview_base = current_revision(ctx);
    ctx->preview_ready = true;
    return PYA_OK;
}

pya_status pya_commit_preview(pya_context *ctx, const char *actor, const char *reason) {
    pya_status result;
    if (ctx == NULL || !ctx->preview_ready) return PYA_NOT_FOUND;
    if (ctx->preview_base != current_revision(ctx)) {
        ctx->preview_ready = false;
        return PYA_STALE;
    }
    result = append_snapshot(ctx, ctx->preview, ctx->preview_size, actor, reason);
    if (result == PYA_OK) ctx->preview_ready = false;
    return result;
}

pya_status pya_undo_to(pya_context *ctx, uint64_t revision, const char *actor) {
    size_t i;
    const pya_snapshot *target = NULL;
    if (ctx == NULL || ctx->history_count == 0u) return PYA_INVALID;
    for (i = 0u; i < ctx->history_count; ++i) {
        if (ctx->history[i].revision == revision) target = &ctx->history[i];
    }
    if (target == NULL) return PYA_NOT_FOUND;
    return append_snapshot(ctx, target->state, target->size, actor, "restore");
}

static bool append_text(char *out, size_t cap, size_t *used, const char *text) {
    int written;
    if (*used >= cap) return false;
    written = snprintf(out + *used, cap - *used, "%s", text);
    if (written < 0 || (size_t)written >= cap - *used) return false;
    *used += (size_t)written;
    return true;
}

pya_status pya_export_json(const pya_context *ctx, char *out, size_t capacity) {
    size_t i, j, used = 0u;
    char part[128];
    if (ctx == NULL || out == NULL || capacity == 0u || ctx->history_count == 0u) return PYA_INVALID;
    out[0] = '\0';
    if (!append_text(out, capacity, &used, "{\"schema\":\"pytyliki.agency.v1\",\"events\":[")) return PYA_BUFFER_SMALL;
    for (i = 0u; i < ctx->history_count; ++i) {
        const pya_snapshot *row = &ctx->history[i];
        int n = snprintf(part, sizeof(part), "%s{\"revision\":%llu,\"actor\":\"%s\",\"reason\":\"%s\",\"state_hex\":\"",
                         i == 0u ? "" : ",", (unsigned long long)row->revision, row->actor, row->reason);
        if (n < 0 || (size_t)n >= sizeof(part) || !append_text(out, capacity, &used, part)) return PYA_BUFFER_SMALL;
        for (j = 0u; j < row->size; ++j) {
            n = snprintf(part, sizeof(part), "%02x", (unsigned)row->state[j]);
            if (n != 2 || !append_text(out, capacity, &used, part)) return PYA_BUFFER_SMALL;
        }
        if (!append_text(out, capacity, &used, "\"}")) return PYA_BUFFER_SMALL;
    }
    (void)snprintf(part, sizeof(part), "],\"revision\":%llu}", (unsigned long long)current_revision(ctx));
    return append_text(out, capacity, &used, part) ? PYA_OK : PYA_BUFFER_SMALL;
}

pya_status pya_action_allowed(uint32_t required, uint32_t granted, bool irreversible,
                              bool human_confirmed) {
    if ((required & granted) != required) return PYA_INVALID;
    if (irreversible && !human_confirmed) return PYA_NEEDS_CONFIRMATION;
    return PYA_OK;
}

pya_ui_profile pya_adapt_ui(bool in_vehicle, bool noisy, bool visual_fatigue, bool one_hand) {
    pya_ui_profile p = {44u, 100u, false, false, false, false};
    if (in_vehicle || one_hand) p.min_target_px = 56u;
    if (visual_fatigue) { p.text_scale_percent = 125u; p.soft_contrast = true; }
    if (in_vehicle) { p.voice_primary = true; p.one_hand = true; }
    if (noisy) p.captions = true;
    if (one_hand) p.one_hand = true;
    return p;
}

pya_status pya_merge(pya_shared_value *current, const pya_shared_value *incoming) {
    if (current == NULL || incoming == NULL || !incoming->present ||
        incoming->key[0] == '\0' || incoming->actor[0] == '\0') return PYA_INVALID;
    if (!current->present || incoming->lamport > current->lamport ||
        (incoming->lamport == current->lamport && strcmp(incoming->actor, current->actor) > 0)) {
        *current = *incoming;
    }
    return PYA_OK;
}

pya_status pya_attention(pya_context *ctx, const char *day, unsigned daily_budget,
                         bool urgent, bool *deliver_now) {
    if (ctx == NULL || deliver_now == NULL || !text_copy((char[PYA_TEXT_MAX]){0}, PYA_TEXT_MAX, day)) return PYA_INVALID;
    if (strcmp(ctx->attention_day, day) != 0) {
        (void)text_copy(ctx->attention_day, sizeof(ctx->attention_day), day);
        ctx->used_attention = 0u;
    }
    if (urgent) { *deliver_now = true; return PYA_OK; }
    if (ctx->used_attention >= daily_budget) { *deliver_now = false; return PYA_OK; }
    ctx->used_attention++;
    *deliver_now = true;
    return PYA_OK;
}

pya_status pya_memory_put(pya_memory *slot, const char *key, const char *value,
                          const char *subject, const char *scope, const char *consumer,
                          uint64_t expires_ms) {
    if (slot == NULL) return PYA_INVALID;
    memset(slot, 0, sizeof(*slot));
    if (!text_copy(slot->key, sizeof(slot->key), key) ||
        !text_copy(slot->value, sizeof(slot->value), value) ||
        !text_copy(slot->subject, sizeof(slot->subject), subject) ||
        !text_copy(slot->scope, sizeof(slot->scope), scope) ||
        !text_copy(slot->consumer, sizeof(slot->consumer), consumer)) return PYA_INVALID;
    slot->expires_ms = expires_ms; slot->present = true;
    return PYA_OK;
}

const char *pya_memory_get(const pya_memory *slot, const char *scope,
                           const char *consumer, uint64_t now_ms) {
    if (slot == NULL || !slot->present || slot->expires_ms < now_ms ||
        strcmp(slot->scope, scope) != 0 || strcmp(slot->consumer, consumer) != 0) return NULL;
    return slot->value;
}

void pya_memory_forget(pya_memory *slot) {
    if (slot != NULL) memset(slot, 0, sizeof(*slot));
}

pya_status pya_receipt_add(pya_privacy_receipt *slot, const char *subject,
                            const char *field, const char *purpose,
                            const char *destination, uint64_t at_ms) {
    if (slot == NULL) return PYA_INVALID;
    memset(slot, 0, sizeof(*slot));
    if (!text_copy(slot->subject, sizeof(slot->subject), subject) ||
        !text_copy(slot->field, sizeof(slot->field), field) ||
        !text_copy(slot->purpose, sizeof(slot->purpose), purpose) ||
        !text_copy(slot->destination, sizeof(slot->destination), destination)) return PYA_INVALID;
    slot->at_ms = at_ms; slot->present = true;
    return PYA_OK;
}

void pya_receipt_forget_subject(pya_privacy_receipt *receipts, size_t count,
                                const char *subject) {
    size_t i;
    if (receipts == NULL || subject == NULL) return;
    for (i = 0u; i < count; ++i) {
        if (receipts[i].present && strcmp(receipts[i].subject, subject) == 0)
            memset(&receipts[i], 0, sizeof(receipts[i]));
    }
}

pya_status pya_proposal_confirm(pya_proposal *proposal, bool human_confirmed) {
    if (proposal == NULL || !proposal->pending || !proposal->irreversible) return PYA_INVALID;
    if (!human_confirmed) return PYA_NEEDS_CONFIRMATION;
    proposal->pending = false;
    return PYA_OK;
}
