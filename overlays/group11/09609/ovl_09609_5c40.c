#include "scene.h"
#include "vu0.h"

extern void effect_caster_weapon_sync_pobj_pos(P8PObj *);

void reels_attack_aura_free(void) {
    particle_mgr_free(&g_particle_mgr, &g_scene->objects[13]);
}

void reels_aurochs_charge_start(void) {
    P8PppMgr *d;
    FlightScene *s = g_scene;
    P8PObj *w = &s->objects[5];

    d = &g_particle_mgr;
    particle_mgr_start(d, w, 5, 0, 0, 0, 0.4f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -5.0f;

    w = &s->objects[33];
    particle_mgr_start(d, w, 0x21, 0, 0, 0, 0.08f);
    w->rot.v.y = s->yaw;
    w->on_tick = effect_caster_weapon_sync_pobj_pos;
}

void reels_aurochs_ground_aura_start(void) {
    FlightScene *s = g_scene;
    P8PObj *w = &s->objects[16];

    particle_mgr_start(&g_particle_mgr, w, 0x10, 0, 0, 0, 0.2f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -17.0f;
}
