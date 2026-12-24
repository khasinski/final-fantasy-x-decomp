#include "p7_overlay.h"

/* F3 TU rank 13 without its first two functions (see ovl_09053_f3_01b01f18.c). */

int effect_target_is_flying(int idx)
{
    int v = effect_target_get_model_id(idx);
    int *p;

    for (p = g_flying_model_ids; *p != -1; p++) {
        if (*p == v) {
            return 1;
        }
    }
    return MsGetChrFly(effect_target_get_chr_id(idx));
}

int effect_target_can_move(int idx)
{
    return MsCheckChrDisableMove(effect_target_get_chr_id(idx)) == 0;
}

int effect_target_can_jump(int idx)
{
    return MsCheckChrDisableJump(effect_target_get_chr_id(idx)) == 0;
}

int effect_target_is_party(int idx)
{
    return MsGetRamChrMonster(effect_target_get_chr_id(idx)) == 0;
}

void effect_target_set_motion_speed(int idx, int speed)
{
    int chr;

    if (g_targets.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsEffectSetSpeed(chr, speed);
            return;
        }
    } else if (speed < 0) {
        speed = 256;
    }
    Ch_SetMotionSpeed(effect_target_get_handle(idx), speed);
}

int effect_target_get_normal_motion_speed(int idx)
{
    return MsGetChrMotionSpeedNormal(effect_target_get_chr_id(idx));
}
