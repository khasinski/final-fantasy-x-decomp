#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"

extern int Ch_SetHideEffect(s32, s32);
extern void blitz_ace_speedlines_update(void);
extern void *effect_target_get_handle(s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

void blitz_ace_kick_pose_start(void)
{
    u8 *s0 = D_01B0A5F0;
    void *s1;

    copy_vec(s0 + 0x1BA0, s0 + 0x1C10);
    *(float *)(s0 + 0x1BA4) -= 40.0f;
    s1 = effect_target_get_handle(1);
    if (*(s32 *)(s0 + 0x1F1C) != -1) {
        Ch_BindToElem(s1, 0, 0);
    }
    Ch_BindToElem(s1, effect_target_get_handle(-1), 18);
    s0 += 0x850;
    particle_mgr_start(D_01B0A508, s0, 7, 0, 0, 0, 0.001f);
    *(void (**)(void))(s0 + 0x104) = blitz_ace_speedlines_update;
    s0[0x126] = 2;
    *(s32 *)(s0 + 0x120) = 6;
    Ch_SetHideEffect(effect_target_get_weapon_handle(-1, 0), 1);
}
