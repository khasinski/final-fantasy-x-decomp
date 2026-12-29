#include "shared/battle/effect_types.h"

extern u8 g_effect_oef2_data[];

extern void effect_vibrate_stream_play(void *, int, int);

void wakizashi_hit_vibrate_cb(P8PObj *hit)
{
    effect_vibrate_stream_play(g_effect_oef2_data, 2, 1);
    hit->on_tick = 0;
}
