#include "common.h"

extern s32 effect_target_get_handle(s32);
extern void fn_00110300(s32, float);

void effect_target_set_rot(s32 a0, float f12) {
    fn_00110300(effect_target_get_handle(a0), f12);
}

void effect_target_set_yaw(s32 a0, float f12) {
    f12 = 4.7123889923095703f - f12;
    if (f12 > 3.1415927410125732f) {
        f12 -= 6.2831854820251465f;
    } else if (f12 < -3.1415927410125732f) {
        f12 += 6.2831854820251465f;
    }
    effect_target_set_rot(a0, f12);
}
