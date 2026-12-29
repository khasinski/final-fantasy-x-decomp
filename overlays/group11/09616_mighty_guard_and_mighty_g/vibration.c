#include "shared/battle/effect_types.h"

extern unsigned char g_ovl_res[];
extern void effect_vibrate_stream_play(void *, int, int);

/* Particle callback: one vibration, then no more calls. */
void mighty_guard_vibrate_cb(P8PObj *particle)
{
    effect_vibrate_stream_play(g_ovl_res, 0, 0);
    particle->on_tick = 0;
}
