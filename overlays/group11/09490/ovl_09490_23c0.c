#include "trail_scene.h"

extern s32 g_status_charge_particle_ids[];

void reels_status_charge_start(EffectScript *script) {
    TrailScene *s = g_scene;
    TrailVolley *sub = &s->volley;
    s32 id = script->reg[0].number;
    s32 idx;
    P8PObj *w;

    sub->mode = id;
    idx = g_status_charge_particle_ids[id];
    w = &s->objects[idx];
    particle_mgr_start(&g_particle_mgr, w, idx, 0, 0, 0, 0.12f);
    sub->source = w;
    w->on_tick = effect_caster_weapon_sync_pobj_pos;
    *(w->rot.f + 1) = s->yaw;
}
