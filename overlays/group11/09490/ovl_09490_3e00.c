#include "trail_scene.h"

#include "ovl_resident.h"
struct Vec4;
s32 Ch_SetHideEffect(struct Chr *a, s32 b);

void effect_caster_weapon_get_pos(float *arg0) {
    Ch_ElemGetPos(effect_caster_weapon_get_handle(), 0, 0, (struct Vec4 *)arg0);
    arg0[3] = 1.0f;
}

void effect_caster_weapon_hide(void) {
    Ch_SetHideEffect(effect_caster_weapon_get_handle(), 1);
}

void effect_caster_weapon_show(void) {
    Ch_SetHideEffect(effect_caster_weapon_get_handle(), 0);
}
