#include "common.h"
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
    u8 padE0[0x50];
} Ovl09474Obj_01b027d8;

typedef struct {
    u8 pad0[0x0E];
    u8 b0E;
} OvlSub08;

typedef struct {
    u8 pad0[0x08];
    OvlSub08 *p08;
    u8 pad0C[0x158];
    float *p164;
} Ovl09474Arg;

typedef struct {
    Ovl09474Obj_01b027d8 obj[9];
    u8 padAB0[0x120];
    float vecBD0[4][4];
    float vecC10[4][4];
    u8 padC50[0x80];
    float vecCD0[4];
    u8 bufCE0[0x1E8];
    float fEC8;
    int fECC;
    int fED0;
} Ovl09474State_01b027d8;

extern u8 g_particle_mgr;
extern Ovl09474State_01b027d8 *g_scene;
extern int g_warp_grid_hook_id;

extern void sceVu0CopyVectorXYZ(void *, void *);
extern void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_color_flash_start(void *, int);

void yojimbo_summon_warp_grid_start(void) {
    Ovl09474State_01b027d8 *s = g_scene;
    g_warp_grid_hook_id = op_func_after_ot3d_set(yojimbo_summon_warp_grid_cb, 0, 0, 0);
    s->fECC = 50;
    s->fED0 = 0;
}

void yojimbo_summon_portal_open_start(void) {
    int c[4];
    Ovl09474State_01b027d8 *s = g_scene;
    Ovl09474Obj_01b027d8 *obj;
    u8 *p;

    obj = &s->obj[8];
    particle_mgr_start(&g_particle_mgr, obj, 8, 0, 0, 0, 0.01f);
    copy_vec(obj->pos, s->vecCD0);
    obj->rotC0[0] = -1.57079637f;
    obj->rotC0[1] = s->fEC8;
    obj->pos[1] -= 30.0f;

    p = s->bufCE0;
    p[0x87] = 0x40;
    *(int *)(p + 0x88) = 0x82;
    p[0x98] = 0x44;
    p[0x83] = 0;
    p[0x82] = 0;
    p[0x81] = 0;
    p[0x80] = 0;
    p[0x84] = 0;
    p[0x85] = 0;
    p[0x86] = 0;
    p[0x99] = 0;
    effect_color_flash_start(p, 20);

    c[0] = 0;
    c[1] = 0;
    c[2] = 0;
    c[3] = 128;
    yiSetBackColor(c);
}

void yojimbo_summon_emit_point_light(Ovl09474Arg *a0, Ovl09474Obj_01b027d8 *a1) {
    float mat[16];
    float v[4];
    Ovl09474State_01b027d8 *s = g_scene;
    int idx = a0->p08->b0E;
    float *src = a0->p164;
    float *dst1 = s->vecBD0[idx];
    float *dst2 = s->vecC10[idx];

    sceVu0UnitMatrix(mat);
    mat[0] = a1->f60;
    mat[5] = a1->f64;
    mat[10] = a1->f68;
    sceVu0RotMatrix(mat, mat, a1->rotC0);
    sceVu0CopyVectorXYZ(&mat[12], a1->pos);
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, mat, v);
    dst1[0] = v[0];
    dst1[1] = v[1];
    dst1[2] = v[2];
    dst1[3] = 10.0f;
    dst2[0] = 0.5f;
    dst2[1] = 0.5f;
    dst2[2] = 0.5f;
    dst2[3] = 1.0f;
}
