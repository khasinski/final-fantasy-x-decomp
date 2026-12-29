#include "shared/battle/effect_types.h"

extern void effect_target_get_bone_pos(s32, s32, void *, void *);
extern void effect_vibrate_stream_play(void *, s32, s32);

extern u8 g_effect_oef2_data;

void stone_breath_attach_bone11_cb(P8PObj *pobj)
{
    effect_target_get_bone_pos(-1, 11, 0, pobj->trans.f);
}

void stone_breath_vibrate_cb(P8PObj *pobj)
{
    effect_vibrate_stream_play(&g_effect_oef2_data, 2, 0);
    pobj->on_tick = 0;
}
