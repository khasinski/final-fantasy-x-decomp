/* 09463 callback clear helper (56 B, 09463 @ 0x01B01038). */

#include "common.h"

typedef struct {
    u8 pad00[0x104];
    void *p104;
} EffSlot_09463;

extern u8 g_effect_oef2_data[];
extern void effect_vibrate_stream_play(void *, int, int);

void bomb_self_destruct_vibrate_cb(EffSlot_09463 *o)
{
    effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    o->p104 = 0;
}
