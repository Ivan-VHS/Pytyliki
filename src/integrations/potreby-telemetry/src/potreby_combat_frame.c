#include "pytyliki/potreby_combat_frame.h"
static void byte_add(uint32_t *hash, uint8_t value) { *hash = (*hash ^ value) * UINT32_C(16777619); }
static void u16_add(uint32_t *h, uint16_t v) { byte_add(h,(uint8_t)v); byte_add(h,(uint8_t)(v>>8u)); }
static void u32_add(uint32_t *h, uint32_t v) {
    byte_add(h,(uint8_t)v); byte_add(h,(uint8_t)(v>>8u)); byte_add(h,(uint8_t)(v>>16u)); byte_add(h,(uint8_t)(v>>24u));
}
static void u64_add(uint32_t *h, uint64_t v) { u32_add(h,(uint32_t)v); u32_add(h,(uint32_t)(v>>32u)); }
bool ptl_potreby_frame_valid(const PtlPotrebyCombatFrame *f) {
    if (f == 0) return false;
    if (f->cell_index >= PTL_POTREBY_CELL_COUNT || f->micro_step >= PTL_POTREBY_MAX_STEPS) return false;
    if (f->action_player_one > 2u || f->action_player_two > 2u || f->phase > 4u) return false;
    if (f->x_player_one > 1280u || f->x_player_two > 1280u) return false;
    return true;
}
uint32_t ptl_potreby_frame_checksum(const PtlPotrebyCombatFrame *f) {
    uint32_t hash = UINT32_C(2166136261);
    if (!ptl_potreby_frame_valid(f)) return 0u;
    u64_add(&hash,f->frame); u32_add(&hash,f->seed);
    u16_add(&hash,f->hp_player_one); u16_add(&hash,f->hp_player_two);
    u16_add(&hash,f->x_player_one); u16_add(&hash,f->x_player_two);
    byte_add(&hash,f->cell_index); byte_add(&hash,f->micro_step);
    byte_add(&hash,f->action_player_one); byte_add(&hash,f->action_player_two);
    byte_add(&hash,f->combo_player_one); byte_add(&hash,f->combo_player_two);
    byte_add(&hash,f->phase); byte_add(&hash,f->flags);
    return hash;
}
