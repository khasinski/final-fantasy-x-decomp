#include "trail_scene.h"

extern u8 D_01B0B378[];
extern s32 D_01B0B38C;

extern float effect_target_get_yaw(s32);
extern void effect_motion_seq_end(void *, s32);

void reels_scene_state_reset(void) {
    TrailScene *s = D_01B0B398;

    effect_target_get_pos(-1, s->origin.f, 0);
    s->yaw = effect_target_get_yaw(-1);
    s->sequenceState = 0;
    s->sequenceIndex = 0;
    s->sequenceDone = 0;
    D_01B0B38C = 1;
}

void reels_scene_cleanup(void) {
    effect_motion_seq_end(D_01B0B378, 0);
    effect_caster_weapon_show();
}
