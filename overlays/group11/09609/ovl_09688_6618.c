#include "../09688/scene.h"

extern s32 D_01B0DC9C;

extern void overdrive_reel_reset(void);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, float *, s32);

void reels_overdrive_state_reset(void) {
    Scene9688 *work = D_01B0DCA8;
    float f;

    effect_target_get_pos(-1, work->origin, 0);
    f = effect_target_get_yaw(-1);
    work->done = 0;
    work->state = 0;
    work->slot_idx = 0;
    work->heading = f;
    D_01B0DC9C = 1;
    overdrive_reel_reset();
}
