#include "trail_scene.h"

extern s32 D_01B00A30[];

void reels_status_charge_start(EffectScript *arg0) {
    TrailScene *s = D_01B0B398;
    TrailVolley *sub = &s->volley;
    s32 id = arg0->reg[0].number;
    s32 idx;
    P8PObj *w;

    sub->mode = id;
    idx = D_01B00A30[id];
    w = &s->objects[idx];
    particle_mgr_start(&D_01B0B2D0, w, idx, 0, 0, 0, 0.12f);
    sub->source = w;
    w->on_tick = func_01B046A8;
    *(w->rot.f + 1) = s->yaw;
}
