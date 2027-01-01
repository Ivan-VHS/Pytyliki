#include "pytyliki/potreby_combat_frame.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    PtlPotrebyCombatFrame f; memset(&f,0,sizeof(f));
    f.frame=123456u; f.seed=UINT32_C(0x12345678);
    f.hp_player_one=100u; f.hp_player_two=94u;
    f.x_player_one=410u; f.x_player_two=820u;
    f.cell_index=7u; f.micro_step=14u; f.action_player_one=1u;
    f.action_player_two=2u; f.combo_player_one=2u; f.phase=1u;
    assert(ptl_potreby_frame_valid(&f));
    const uint32_t first=ptl_potreby_frame_checksum(&f);
    assert(first!=0u && first==ptl_potreby_frame_checksum(&f));
    f.hp_player_two=(uint16_t)(f.hp_player_two-1u);
    assert(first!=ptl_potreby_frame_checksum(&f));
    f.cell_index=8u; assert(!ptl_potreby_frame_valid(&f));
    assert(ptl_potreby_frame_checksum(&f)==0u);
    puts("PYTYLIKI POTREBY COMBAT TELEMETRY: PASS");
    return 0;
}
