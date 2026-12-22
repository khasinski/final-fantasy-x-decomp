#include "trail_scene.h"
#include "vu0.h"

void reels_attack_aura_free(void) {
    particle_mgr_free(&D_01B0B2D0, &D_01B0B398->objects[16]);
}

void reels_aurochs_charge_start(void) {
    P8PppMgr *d;
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[6];

    d = &D_01B0B2D0;
    particle_mgr_start(d, w, 6, 0, 0, 0, 0.4f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -5.0f;

    w = &s->objects[34];
    particle_mgr_start(d, w, 0x22, 0, 0, 0, 0.08f);
    w->rot.v.y = s->yaw;
    w->on_tick = func_01B046A8;
}

void reels_aurochs_ground_aura_start(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];

    particle_mgr_start(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.2f);
    MMI_COPY_LQ_A3(&w->trans, &s->origin);
    TRAIL_SQ_A3(&w->trans, &s->origin);
    w->rot.v.y = s->yaw;
    w->offset.v.z = -17.0f;
}
