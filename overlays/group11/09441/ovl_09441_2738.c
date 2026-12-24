#include "scene.h"

extern u8 g_effect_oef2_data[];

void effect_apply_damage(int, int);
void effect_vibrate_stream_play(void *resource, int entry, int vibration);

void tornado_target_track_pos(P8PObj *pobj)
{
    effect_target_get_pos(pobj->param.chr, pobj->trans.f, 4);
}

void tornado_target_hit_cb(P8PObj *pobj)
{
    effect_apply_damage(pobj->param.chr, 0);
    effect_vibrate_stream_play(g_effect_oef2_data, 0, 3);
}
