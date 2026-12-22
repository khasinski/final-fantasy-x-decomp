#include "effect_script.h"
#include "common.h"
#include "ffx/op_timed.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B0A600;
extern s32 D_01B0A604;
extern s32 D_01B0A608;
extern s32 D_01B0A60C;

extern void MsEffectLimitStart(s32, s32);
extern int MsEffectLimitSync(s32);
extern void func_01B014C0(void *arg0, void *arg1);
extern s32 effect_target_get_chr_id(s32);

void effect_limit_overlay_init(void) {
    D_01B0A600 = 10;
    D_01B0A604 = 0;
    D_01B0A60C = 0;
    D_01B0A5FC = op_func_after_ot3d_set(func_01B014C0, 0, 0, 0);
}

void effect_limit_overlay_step(EffectScript *arg0) {
    s32 v = effect_target_get_chr_id(-1);

    switch (D_01B0A604) {
    case 0:
        D_01B0A600--;
        if (D_01B0A600 <= 0) {
            MsEffectLimitStart(v, 0);
            D_01B0A604 = 1;
        }
        break;
    case 1:
        if (MsEffectLimitSync(v) >= 0) {
            D_01B0A600 = 0;
            D_01B0A604 = 2;
        }
        break;
    case 2:
        D_01B0A600++;
        if (D_01B0A600 >= 10) {
            D_01B0A604 = 3;
            arg0->state = EFFECT_SCRIPT_RUNNING;
        }
        break;
    }
}

void effect_limit_overlay_free(void) {
    Sg_SetPause(0);
    op_func_after_ot3d_free(D_01B0A5FC);
    D_01B0A5FC = -1;
    D_01B0A608 = MsGetDamageLimit(D_01B0A500, effect_target_get_chr_id(0));
}
