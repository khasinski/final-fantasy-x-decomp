#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x60];
    float f60;
    float f64;
    float f68;
    float f6C;
    s16 h70;
    s16 h72;
    s16 h74;
    s16 h76;
    u8 pad78[0x08];
    float m80[16];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x10];
    int w118;
    u8 pad11C[0x04];
    int w120;
    u8 pad124[0x02];
    u8 b126;
    u8 pad127[0x09];
} SubObj_09494_2790;

typedef struct {
    u8 pad00[0x5F0];
    SubObj_09494_2790 s5F0;    /* 0x5F0 */
    u8 pad720[0x130];
    SubObj_09494_2790 s850;    /* 0x850 */
    u8 pad980[0x11D0];
    u8 f1B50[0x40]; /* 0x1B50 */
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 f1BB0[0x30]; /* 0x1BB0 */
    Vec4 v1BE0;     /* 0x1BE0 */
    Vec4 v1BF0;     /* 0x1BF0 */
    Vec4 v1C00;     /* 0x1C00 */
    Vec4 v1C10;     /* 0x1C10 */
    Vec4 v1C20;     /* 0x1C20 */
    Vec4 v1C30;     /* 0x1C30 */
    Vec4 v1C40;     /* 0x1C40 */
    u8 pad1C50[0x2C0];
    float f1F10;    /* 0x1F10 */
    int w1F14;      /* 0x1F14 */
    int w1F18;      /* 0x1F18 */
    int w1F1C;      /* 0x1F1C */
    int w1F20;      /* 0x1F20 */
} Ovl09494Work_09494_2790;

extern u8 g_particle_mgr[];
extern Ovl09494Work_09494_2790 *g_scene_work;
extern int g_limit_mode;

extern void Ch_SetDirF(void *, float);

extern void *effect_target_get_handle(int);
extern void effect_target_set_pos(int, void *);
extern void effect_target_get_opt_pos(int, int, void *);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void particle_mgr_free(void *, void *);
extern float effect_camera_get_depth_scale(void);

void blitz_ace_speedlines_update(SubObj_09494_2790 *o);
void blitz_ace_track_ball_opt6_once(SubObj_09494_2790 *o);

void blitz_ace_ball_clear_mtx(void)
{
    effect_target_set_org_mtx(1, 0);
}

void blitz_ace_place_partner(void)
{
    Ovl09494Work_09494_2790 *w = g_scene_work;
    float a;
    float b;
    void *h;

    effect_target_set_pos(2, &w->v1C10);
    a = w->f1F10 + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = effect_target_get_handle(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    Ch_SetDirF(h, b);
}

void blitz_ace_speedlines_update(SubObj_09494_2790 *o)
{
    float m0[16];
    float m1[16];
    Vec4 off;
    float s;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(o->m80, m1);
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 5.0f;
    off.w = 1.0f;
    sceVu0ApplyMatrix(&o->vD0, o->m80, &off);
    o->vD0.w = 1.0f;
    s = effect_camera_get_depth_scale() * 0.00100000005f;
    o->f6C = s;
    o->f68 = s;
    o->f64 = s;
    o->f60 = s;
    if (o->w118 >= 0x1C) {
        int a;
        if (o->w120 > 0) {
            o->w120--;
        }
        a = (o->w120 << 12) / 6;
        o->h76 = a;
        o->h74 = a;
        o->h72 = a;
        o->h70 = a;
    }
}

void blitz_ace_uw_kick_pose_start(void)
{
    Ovl09494Work_09494_2790 *w = g_scene_work;
    SubObj_09494_2790 *s;
    void *h;

    copy_vec(&w->v1BA0, &w->v1C10);
    h = effect_target_get_handle(1);
    if (w->w1F1C != -1) {
        Ch_BindToElem(h, 0, 0);
    }
    s = &w->s850;
    Ch_BindToElem(h, effect_target_get_handle(-1), 0x12);
    particle_mgr_start(g_particle_mgr, s, 7, 0, 0, 0, 0.00100000005f);
    s->p104 = (void *)blitz_ace_speedlines_update;
    s->b126 = 2;
    s->w120 = 6;
}

int blitz_ace_is_kick_timed_miss(void)
{
    return g_limit_mode == 0;
}

void blitz_ace_track_ball_opt6_once(SubObj_09494_2790 *o)
{
    effect_target_get_opt_pos(1, 6, &o->vD0);
    o->p104 = 0;
}

void blitz_ace_kick_flash_start(void)
{
    Ovl09494Work_09494_2790 *w = g_scene_work;
    SubObj_09494_2790 *s = &w->s5F0;

    particle_mgr_start(g_particle_mgr, s, 5, 12, 0, 0, 0.00700000022f);
    s->fC0 = 0.785398185f;
    s->p104 = (void *)blitz_ace_track_ball_opt6_once;
    s->fC4 = w->f1F10;
}

void blitz_ace_ball_unbind(void)
{
    Ch_BindToElem(effect_target_get_handle(1), 0, 0);
}

void blitz_ace_speedlines_stop(void)
{
    particle_mgr_free(g_particle_mgr, &g_scene_work->s850);
}
