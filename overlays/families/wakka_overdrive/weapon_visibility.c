#include "shared/battle/overdrive/shot_scene_resources.h"

#include "shared/battle/resident_api.h"
struct Vec4;
s32 Ch_SetHideEffect(struct Chr *a, s32 b);

void effect_caster_weapon_get_pos(float *pos) {
    Ch_ElemGetPos(effect_caster_weapon_get_handle(), 0, 0, (struct Vec4 *)pos);
    pos[3] = 1.0f;
}

void effect_caster_weapon_hide(void) {
    Ch_SetHideEffect(effect_caster_weapon_get_handle(), 1);
}

void effect_caster_weapon_show(void) {
    Ch_SetHideEffect(effect_caster_weapon_get_handle(), 0);
}
