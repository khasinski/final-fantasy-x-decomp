#include "common.h"
#include "shared/battle/resident_api.h"

extern u8 g_caster_motion_seq;

extern void effect_motion_seq_end(void *, s32);

void reels_scene_cleanup_unpause(void) {
    Sg_SetPause(0);
    effect_motion_seq_end(&g_caster_motion_seq, 0);
}
