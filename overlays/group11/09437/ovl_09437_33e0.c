#include "common.h"

#include "vector_ops.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[0x4];
    Vec4 pos;
    u8 padE0[0x50];
} Ovl09437Obj; /* size 0x130 */

typedef struct {
    Ovl09437Obj obj[22]; /* 0x0000..0x1A20 */
    u8 pad1A20[0x170];
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 pad1BB0[0x60];
    Vec4 v1C10;     /* 0x1C10 */
    u8 pad1C20[0x10];
    Vec4 v1C30;     /* 0x1C30 */
    u8 pad1C40[0x1D0];
    u8 f1E10[0x100];/* 0x1E10 */
    float f1F10;    /* 0x1F10 */
    u8 pad1F14[0x18];
    s32 w1F2C;      /* 0x1F2C */
} Ovl09437Work;

extern Ovl09437Work *g_scene_work;
extern u8 g_particle_mgr[];

extern s32 particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);

void blitz_ace_landing_start(void) {
    Ovl09437Work *w = g_scene_work;
    Ovl09437Obj *o;

    copy_vec(&w->v1BA0, &w->v1C10);
    o = &w->obj[9];
    particle_mgr_start(g_particle_mgr, o, 9, 96, 0, 0, 0.016f);
    copy_vec(&o->pos, &w->v1C10);
    o->rot[1] = w->f1F10;
    effect_screen_fade_gray_start(w->f1E10, 30, 60, 0.5f, 1.0f);
}

void blitz_ace_backflip_return_start(void) {
    Ovl09437Work *w = g_scene_work;

    copy_vec(&w->v1C30, &w->v1BA0);
    w->v1C30.y = w->v1C10.y - 100.0f;
    wrap_angle(&w->v1B90.x, 3.1415927f);
    w->w1F2C = 20;
}
