#include "shared/battle/overdrive/shot_scene_resources.h"

extern u8 g_caster_motion_seq[];
extern s32 g_caster_motion_seq_done;

extern float effect_target_get_yaw(s32);
extern void effect_motion_seq_end(void *, s32);

void reels_scene_state_reset(void) {
    TrailScene *s = g_scene;

    effect_target_get_pos(-1, s->origin.f, 0);
    s->yaw = effect_target_get_yaw(-1);
    s->sequenceState = 0;
    s->sequenceIndex = 0;
    s->sequenceDone = 0;
    g_caster_motion_seq_done = 1;
}

void reels_scene_cleanup(void) {
    effect_motion_seq_end(g_caster_motion_seq, 0);
    effect_caster_weapon_show();
}
