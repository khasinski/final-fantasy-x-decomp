#include "common.h"

typedef struct {
    u8 pad00[0x104];
    void *fn104;
} Ovl09476Obj_1778;

extern u8 g_effect_oef2_data[];

extern void effect_vibrate_stream_play(void *, int, int);

void wakizashi_hit_vibrate_cb(Ovl09476Obj_1778 *obj)
{
    effect_vibrate_stream_play(g_effect_oef2_data, 2, 1);
    obj->fn104 = 0;
}
