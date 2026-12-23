#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

extern void func_0029A860(void);
extern s32 particle_mgr_update(void *, void *);

void blitz_ace_particle_task(void)
{
    u8 *s0 = D_01B0A5F0;
    s32 r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(D_01B0A508, D_01B0A54C);
    } else {
        r = 0;
    }
    if (r == 1 && *(s32 *)(s0 + 0x1F30) == 1) {
        Ch_SetHideEffect(effect_target_get_weapon_handle(-1, 0), 0);
        func_0029A860();
        MsEffectTerminate(D_01B0A500);
    }
}
