#include "shared/battle/overdrive/reels_scene_work.h"

extern s32 g_caster_motion_seq_done;

extern void overdrive_reel_reset(void);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);

void reels_overdrive_state_reset(void) {
    ReelsScene *work = g_scene;
    float f;

    effect_target_get_pos(-1, work->origin.f, 0);
    f = effect_target_get_yaw(-1);
    work->done = 0;
    work->state = 0;
    work->next = 0;
    work->yaw = f;
    g_caster_motion_seq_done = 1;
    overdrive_reel_reset();
}
