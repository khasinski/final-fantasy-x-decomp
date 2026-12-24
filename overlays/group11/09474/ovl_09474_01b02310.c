#include "p8_particle_setup.h"
#include "animated_particle_slot.h"
#include "ffx/op_timed.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad0[0x60];
    float f60;
    float f64;
    float f68;
    u8 pad6C[0x54];
    float rotC0[4];
    float pos[4];
    u8 padE0[0x24];
    void *f104;
    int f108;
    void *f10C;
    u8 pad110[0x08];
    int f118;
    u8 pad11C[0x14];
} Ovl09474Obj;

typedef struct {
    Ovl09474Obj obj[9];
    void *arrAB0[5];
    u8 padAC4[0x0C];
    float matAD0[16];
    u8 padB10[0xC0];
    float vecBD0[4][4];
    float vecC10[4][4];
    u8 padC50[0x80];
    float vecCD0[4];
    u8 bufCE0[0x160];
    u8 bufE40[0x84];
    void *fEC4;
    float fEC8;
    int fECC;
    int fED0;
    int fED4;
    int fED8;
} Ovl09474State;

extern u8 g_particle_mgr;
extern Ovl09474State *g_scene;
extern int g_warp_grid_hook_id;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void warp_grid_draw(float, int);
extern void yojimbo_summon_get_staff_tip_pos(void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void yojimbo_summon_staff_sparks_cb(Ovl09474Obj *a0) {
    AnimatedParticleSlot *p;
    ShapeAnimation *t;
    float vz;

    if (a0->f118 >= 0x79) {
        a0->f104 = 0;
        return;
    }
    yojimbo_summon_get_staff_tip_pos(a0->pos);
    p = animated_particle_pool_alloc();
    if (p == 0) {
        return;
    }
    t = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
    shape_player_init(&p->animation, t);
    copy_vec(p->pos, a0->pos);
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

void yojimbo_summon_staff_snap_pos_cb(Ovl09474Obj *a0) {
    yojimbo_summon_get_staff_tip_pos(a0->pos);
    a0->f104 = 0;
}

void yojimbo_summon_staff_aura_start(void) {
    Ovl09474State *s = g_scene;
    Ovl09474Obj *obj;

    obj = &s->obj[4];
    particle_mgr_start(&g_particle_mgr, obj, 4, 0, 0, 0, 0.012f);
    copy_vec(obj->pos, s->vecCD0);
    obj->rotC0[1] = s->fEC8;
    obj->pos[1] -= 0.7f;

    obj = &s->obj[3];
    particle_mgr_start(&g_particle_mgr, obj, 3, 58, 0, 0, 0.045f);
    obj->f104 = yojimbo_summon_staff_sparks_cb;
    obj->rotC0[1] = s->fEC8;

    obj = &s->obj[2];
    particle_mgr_start(&g_particle_mgr, obj, 2, 58, 0, 0, 0.045f);
    obj->f104 = yojimbo_summon_staff_snap_pos_cb;
    obj->rotC0[1] = s->fEC8;
}

void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1) {
    Ovl09474State *s = g_scene;
    float f = 0.0f;
    int a = 128;

    if (s->fECC > 0) {
        s->fECC--;
    }
    switch (s->fED0) {
    case 0: {
        int v = s->fECC;
        int n = 50;
        float t = (float)v / 50.0f;
        a = (v * 128) / n;
        f = (1.0f - t) * 1.57079637f + t * f;
        if (v == 0) {
            s->fECC = n;
            s->fED0 = 1;
        }
        break;
    }
    case 1: {
        int v = s->fECC;
        int n = 50;
        float t = (float)v / 50.0f;
        a = ((n - v) * 128) / n;
        f = (1.0f - t) * f + t * 1.57079637f;
        if (v == 0) {
            op_func_after_ot3d_free(g_warp_grid_hook_id);
            g_warp_grid_hook_id = -1;
            s->fED0++;
        }
        break;
    }
    }
    warp_grid_draw(f, a);
}
