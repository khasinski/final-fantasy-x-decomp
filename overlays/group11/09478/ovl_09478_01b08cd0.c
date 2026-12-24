#include "common.h"

extern s32 effect_target_get_handle(s32);
extern void Ch_SetRot(s32, float);

void effect_target_set_rot(s32 target, float rot) {
    Ch_SetRot(effect_target_get_handle(target), rot);
}

void effect_target_set_yaw(s32 target, float yaw) {
    yaw = 4.7123889923095703f - yaw;
    if (yaw > 3.1415927410125732f) {
        yaw -= 6.2831854820251465f;
    } else if (yaw < -3.1415927410125732f) {
        yaw += 6.2831854820251465f;
    }
    effect_target_set_rot(target, yaw);
}
