#ifndef PYTYLIKI_POTREBY_COMBAT_FRAME_H
#define PYTYLIKI_POTREBY_COMBAT_FRAME_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define PTL_POTREBY_CELL_COUNT 8u
#define PTL_POTREBY_MAX_STEPS 18u
#define PTL_POTREBY_HZ 60u
typedef struct PtlPotrebyCombatFrame {
    uint64_t frame;
    uint32_t seed;
    uint16_t hp_player_one, hp_player_two, x_player_one, x_player_two;
    uint8_t cell_index, micro_step, action_player_one, action_player_two;
    uint8_t combo_player_one, combo_player_two, phase, flags;
} PtlPotrebyCombatFrame;
/* Canonical little-endian FNV-1a; struct padding is never included. */
bool ptl_potreby_frame_valid(const PtlPotrebyCombatFrame *frame);
uint32_t ptl_potreby_frame_checksum(const PtlPotrebyCombatFrame *frame);
#ifdef __cplusplus
}
#endif
#endif
