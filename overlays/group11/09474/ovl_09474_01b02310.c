#include "p8_particle_setup.h"
#include "animated_particle_slot.h"
#include "ffx/op_timed.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "yojimbo_scene.h"
extern int g_warp_grid_hook_id;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void warp_grid_draw(float, int);
extern void yojimbo_summon_get_staff_tip_pos(void *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void yojimbo_summon_staff_sparks_cb(P8PObj *pobj) {
    AnimatedParticleSlot *p;
    ShapeAnimation *t;
    float vz;

    if (pobj->frame >= 0x79) {
        pobj->on_tick = 0;
        return;
    }
    yojimbo_summon_get_staff_tip_pos(pobj->trans.f);
    p = animated_particle_pool_alloc();
    if (p == 0) {
        return;
    }
    t = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
    shape_player_init(&p->animation, t);
    copy_vec(p->pos, pobj->trans.f);
    p->velocity[0] = op_random(0.03f);
    p->velocity[1] = op_random(0.04f) + 0.1f;
    vz = op_random(0.03f);
    p->velocity[2] = vz;
    p->angle = 0.0f;
    p->acceleration[0] = p->velocity[0] * -0.01f;
    p->acceleration[1] = 0.003f;
    p->acceleration[2] = vz * -0.01f;
    p->accelerationScale = 1.0f;
    p->baseScale = 0.1f;
    p->life = 24;
    p->colorDuration = 0;
    p->endColor.rgba[0] = 0x60;
    p->endColor.rgba[1] = 0x60;
    p->endColor.rgba[3] = 0x50;
}

void yojimbo_summon_staff_snap_pos_cb(P8PObj *pobj) {
    yojimbo_summon_get_staff_tip_pos(pobj->trans.f);
    pobj->on_tick = 0;
}

void yojimbo_summon_staff_aura_start(void) {
    YojimboWork *s = g_scene;
    P8PObj *obj;

    obj = &s->particles[4];
    particle_mgr_start(&g_particle_mgr, obj, 4, 0, 0, 0, 0.012f);
    copy_vec(obj->trans.f, s->origin.f);
    obj->rot.f[1] = s->yaw;
    obj->trans.f[1] -= 0.7f;

    obj = &s->particles[3];
    particle_mgr_start(&g_particle_mgr, obj, 3, 58, 0, 0, 0.045f);
    obj->on_tick = yojimbo_summon_staff_sparks_cb;
    obj->rot.f[1] = s->yaw;

    obj = &s->particles[2];
    particle_mgr_start(&g_particle_mgr, obj, 2, 58, 0, 0, 0.045f);
    obj->on_tick = yojimbo_summon_staff_snap_pos_cb;
    obj->rot.f[1] = s->yaw;
}

void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1) {
    YojimboWork *s = g_scene;
    float f = 0.0f;
    int a = 128;

    if (s->warpFrames > 0) {
        s->warpFrames--;
    }
    switch (s->warpPhase) {
    case 0: {
        int v = s->warpFrames;
        int n = 50;
        float t = (float)v / 50.0f;
        a = (v * 128) / n;
        f = (1.0f - t) * 1.57079637f + t * f;
        if (v == 0) {
            s->warpFrames = n;
            s->warpPhase = 1;
        }
        break;
    }
    case 1: {
        int v = s->warpFrames;
        int n = 50;
        float t = (float)v / 50.0f;
        a = ((n - v) * 128) / n;
        f = (1.0f - t) * f + t * 1.57079637f;
        if (v == 0) {
            op_func_after_ot3d_free(g_warp_grid_hook_id);
            g_warp_grid_hook_id = -1;
            s->warpPhase++;
        }
        break;
    }
    }
    warp_grid_draw(f, a);
}
