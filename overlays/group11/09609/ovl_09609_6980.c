#include "common.h"
#include "ovl_resident.h"

extern u8 D_01B0DF58;

extern void effect_motion_seq_end(void *, s32);

void reels_scene_cleanup_unpause(void) {
    Sg_SetPause(0);
    effect_motion_seq_end(&D_01B0DF58, 0);
}
