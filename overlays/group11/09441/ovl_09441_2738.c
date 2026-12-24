#include "scene.h"

extern u8 g_effect_oef2_data[];

void effect_apply_damage(int a0, int a1);
void effect_vibrate_stream_play(void *a0, int a1, int a2);

void tornado_target_track_pos(P8PObj *pobj)
{
    effect_target_get_pos(pobj->param.chr, pobj->trans.f, 4);
}

void tornado_target_hit_cb(P8PObj *pobj)
{
    effect_apply_damage(pobj->param.chr, 0);
    effect_vibrate_stream_play(g_effect_oef2_data, 0, 3);
}
