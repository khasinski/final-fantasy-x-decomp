/* 09463 callback clear helper (56 B, 09463 @ 0x01B01038). */

#include "shared/battle/effect_types.h"

extern u8 g_effect_oef2_data[];
extern void effect_vibrate_stream_play(void *, int, int);

void bomb_self_destruct_vibrate_cb(P8PObj *o)
{
    effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    o->on_tick = 0;
}
