#include "scene.h"

extern s32 D_01B0DF6C;

extern void overdrive_reel_reset(void);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);

void reels_overdrive_state_reset(void) {
    FlightScene *work = D_01B0DF78;
    float f;

    effect_target_get_pos(-1, work->origin.f, 0);
    f = effect_target_get_yaw(-1);
    work->done = 0;
    work->state = 0;
    work->next = 0;
    work->yaw = f;
    D_01B0DF6C = 1;
    overdrive_reel_reset();
}
