#include "pytyliki_agency.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    pya_context ctx;
    const char a[] = "profile=A";
    const char b[] = "profile=B";
    char exported[8192];
    bool deliver = false;
    pya_ui_profile ui;
    pya_shared_value shared = {0}, incoming = {0};
    pya_memory memory = {0};
    pya_privacy_receipt receipts[2] = {{0}};
    pya_proposal proposal = {"proposal-1", "export-report", true, true};

    pya_init(&ctx, a, sizeof(a) - 1u);
    assert(pya_preview(&ctx, b, sizeof(b) - 1u) == PYA_OK);
    assert(ctx.history[0].size == sizeof(a) - 1u);
    assert(pya_commit_preview(&ctx, "operator", "preview accepted") == PYA_OK);
    assert(ctx.history[1].size == sizeof(b) - 1u);
    assert(pya_undo_to(&ctx, 0u, "operator") == PYA_OK);
    assert(ctx.history[2].size == sizeof(a) - 1u);
    assert(pya_commit(&ctx, b, sizeof(b) - 1u, "operator", "stale edit", 0u) == PYA_STALE);
    assert(pya_export_json(&ctx, exported, sizeof(exported)) == PYA_OK);
    assert(strstr(exported, "pytyliki.agency.v1") != NULL);

    assert(pya_action_allowed(PYA_CAP_EXPORT, PYA_CAP_EXPORT, true, false) == PYA_NEEDS_CONFIRMATION);
    assert(pya_action_allowed(PYA_CAP_EXPORT, PYA_CAP_EXPORT, true, true) == PYA_OK);
    ui = pya_adapt_ui(true, true, true, true);
    assert(ui.min_target_px >= 56u && ui.voice_primary && ui.captions);

    (void)text_copy; /* API remains C11-only; no hardware access is performed. */
    incoming.present = true;
    strcpy(incoming.key, "deadline"); strcpy(incoming.value, "later"); strcpy(incoming.actor, "zoe");
    incoming.lamport = 4u;
    assert(pya_merge(&shared, &incoming) == PYA_OK);
    assert(strcmp(shared.value, "later") == 0);

    assert(pya_attention(&ctx, "day-1", 1u, false, &deliver) == PYA_OK && deliver);
    assert(pya_attention(&ctx, "day-1", 1u, false, &deliver) == PYA_OK && !deliver);
    assert(pya_attention(&ctx, "day-1", 1u, true, &deliver) == PYA_OK && deliver);

    assert(pya_memory_put(&memory, "cpu", "x86_64", "session-1", "diagnostic", "workbench", 100u) == PYA_OK);
    assert(strcmp(pya_memory_get(&memory, "diagnostic", "workbench", 50u), "x86_64") == 0);
    assert(pya_memory_get(&memory, "diagnostic", "other", 50u) == NULL);
    pya_memory_forget(&memory);
    assert(!memory.present);

    assert(pya_receipt_add(&receipts[0], "session-1", "cpu-model", "profile",
                           "local-report", 1u) == PYA_OK);
    pya_receipt_forget_subject(receipts, 2u, "session-1");
    assert(!receipts[0].present);
    assert(pya_proposal_confirm(&proposal, false) == PYA_NEEDS_CONFIRMATION);
    assert(pya_proposal_confirm(&proposal, true) == PYA_OK);
    puts("pytyliki agency: PASS");
    return 0;
}
