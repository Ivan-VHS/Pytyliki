#ifndef PYTYLIKI_AGENCY_H
#define PYTYLIKI_AGENCY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PYA_STATE_MAX 1024u
#define PYA_HISTORY_MAX 64u
#define PYA_TEXT_MAX 48u
#define PYA_MEMORY_MAX 16u
#define PYA_RECEIPT_MAX 32u
#define PYA_CAP_READ      0x01u
#define PYA_CAP_ANALYZE   0x02u
#define PYA_CAP_EXPORT    0x04u
#define PYA_CAP_EXTERNAL  0x08u

typedef enum {
    PYA_OK = 0, PYA_INVALID, PYA_STALE, PYA_CAPACITY, PYA_NOT_FOUND,
    PYA_NEEDS_CONFIRMATION, PYA_BUFFER_SMALL
} pya_status;

typedef struct {
    uint64_t revision;
    char actor[PYA_TEXT_MAX];
    char reason[PYA_TEXT_MAX];
    size_t size;
    unsigned char state[PYA_STATE_MAX];
} pya_snapshot;

typedef struct {
    pya_snapshot history[PYA_HISTORY_MAX];
    size_t history_count;
    unsigned char preview[PYA_STATE_MAX];
    size_t preview_size;
    uint64_t preview_base;
    bool preview_ready;
    unsigned used_attention;
    char attention_day[PYA_TEXT_MAX];
} pya_context;

typedef struct {
    unsigned min_target_px;
    unsigned text_scale_percent;
    bool voice_primary;
    bool captions;
    bool one_hand;
    bool soft_contrast;
} pya_ui_profile;

typedef struct {
    char key[PYA_TEXT_MAX];
    char value[PYA_TEXT_MAX];
    char actor[PYA_TEXT_MAX];
    uint64_t lamport;
    bool present;
} pya_shared_value;

typedef struct {
    char key[PYA_TEXT_MAX];
    char value[PYA_TEXT_MAX];
    char subject[PYA_TEXT_MAX];
    char scope[PYA_TEXT_MAX];
    char consumer[PYA_TEXT_MAX];
    uint64_t expires_ms;
    bool present;
} pya_memory;

typedef struct {
    char subject[PYA_TEXT_MAX];
    char field[PYA_TEXT_MAX];
    char purpose[PYA_TEXT_MAX];
    char destination[PYA_TEXT_MAX];
    uint64_t at_ms;
    bool present;
} pya_privacy_receipt;

typedef struct {
    char id[PYA_TEXT_MAX];
    char action[PYA_TEXT_MAX];
    bool pending;
    bool irreversible;
} pya_proposal;

void pya_init(pya_context *ctx, const void *initial, size_t size);
pya_status pya_commit(pya_context *ctx, const void *state, size_t size,
                      const char *actor, const char *reason, uint64_t expected_revision);
pya_status pya_preview(pya_context *ctx, const void *state, size_t size);
pya_status pya_commit_preview(pya_context *ctx, const char *actor, const char *reason);
pya_status pya_undo_to(pya_context *ctx, uint64_t revision, const char *actor);
pya_status pya_export_json(const pya_context *ctx, char *out, size_t capacity);
pya_status pya_action_allowed(uint32_t required, uint32_t granted, bool irreversible,
                              bool human_confirmed);
pya_ui_profile pya_adapt_ui(bool in_vehicle, bool noisy, bool visual_fatigue, bool one_hand);
pya_status pya_merge(pya_shared_value *current, const pya_shared_value *incoming);
pya_status pya_attention(pya_context *ctx, const char *day, unsigned daily_budget,
                         bool urgent, bool *deliver_now);
pya_status pya_memory_put(pya_memory *slot, const char *key, const char *value,
                          const char *subject, const char *scope, const char *consumer,
                          uint64_t expires_ms);
const char *pya_memory_get(const pya_memory *slot, const char *scope,
                           const char *consumer, uint64_t now_ms);
void pya_memory_forget(pya_memory *slot);
pya_status pya_receipt_add(pya_privacy_receipt *slot, const char *subject,
                            const char *field, const char *purpose,
                            const char *destination, uint64_t at_ms);
void pya_receipt_forget_subject(pya_privacy_receipt *receipts, size_t count,
                                const char *subject);
pya_status pya_proposal_confirm(pya_proposal *proposal, bool human_confirmed);

#endif
