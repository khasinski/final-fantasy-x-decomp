#include "particle_shake.h"
#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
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
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    Vec4 pos;
    u8 padE0[0x50];
} Ovl09631Obj; /* size 0x130 */

typedef struct {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
} OvlSubBFC;

typedef struct {
    Ovl09631Obj obj[8]; /* 0x000..0x980 */
    u8 f980[0x40]; /* 0x980 */
    Vec4 v9C0;     /* 0x9C0 */
    u8 pad9D0[0x30];
    Vec4 vA00;     /* 0xA00 */
    u8 padA10[0x30];
    Vec4 vA40;     /* 0xA40 */
    Vec4 vA50;     /* 0xA50 */
    Vec4 vA60;     /* 0xA60 */
    u8 padA70[0x18C];
    OvlSubBFC sBFC;/* 0xBFC */
    u8 padC0C[0xC];
    ParticleShake sC18;/* 0xC18 */
    u8 padC48[0x38];
    u8 fC80[0x24C4];/* 0xC80 */
    void *p3144;   /* 0x3144 */
    float f3148;   /* 0x3148 */
    s32 w314C;     /* 0x314C */
} Ovl09631Work_09631;

extern Ovl09631Work_09631 *D_01B0A1E0;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern float bezier_eval_quad(float, float, float, float);
extern void effect_get_saved_back_color(void *);
extern void bahamut_summon_back_color_lerp_start(void *, s32);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern void effect_set_map_draw_group2(s32);
extern void effect_task_free(void *);

void bahamut_summon_lit_descent_step(void) {
    Ovl09631Work_09631 *w = D_01B0A1E0;
    float mtx[4][4];
    float vec[4];
    float t;
    float val;
    s32 cnt;

    wrap_angle(&w->vA40.y, 0.031415928f);

    effect_target_make_scale_rot_mtx(-1, w->f980, &w->vA40);

    {
        Ovl09631Obj *sub = &w->obj[6];
        sub->pos.y += 8.333333f;
        cnt = --w->w314C;
        sub = &w->obj[7];
        sub->pos.y += 8.333333f;
    }
    w->vA50.y += 8.333333f;

    if (cnt == 0) {
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = op_random_p(10.0f) + 30.0f;
        vec[3] = 1.0f;
        sceVu0ApplyMatrix(vec, mtx, vec);
        w->w314C = 40;
        w->vA00.x = w->vA50.x + vec[0];
        w->vA00.y = w->vA50.y + 50.0f;
        w->vA00.z = w->vA50.z + vec[2];
        w->vA00.w = 20.0f;
    }

    t = (float)w->w314C / 40.0f;
    w->vA00.y = (w->vA50.y - 100.0f) * (1.0f - t) + (w->vA50.y + 100.0f) * t;
    val = bezier_eval_quad(0.0f, 1.0f, 0.0f, t);
    w->v9C0.z = val;
    w->v9C0.y = val;
    w->v9C0.x = val;

    Sg_SetFocus(0, func_002EFD78() % 0x8000);
    Sg_SetFocus(1, func_002EFD78() % 0x8000);
}

void bahamut_summon_restore_bg_and_fade(void) {
    u8 buf[16];
    Ovl09631Work_09631 *w = D_01B0A1E0;

    effect_get_saved_back_color(buf);
    bahamut_summon_back_color_lerp_start(buf, 20);
    effect_screen_fade_gray_start(w->fC80, 20, 0, 0.0f, 1.0f);
    effect_set_map_draw_group2(0);
}

void bahamut_summon_stop_aux_task(void) {
    Ovl09631Work_09631 *w = D_01B0A1E0;

    if (w->p3144 != 0) {
        effect_task_free(w->p3144);
        w->p3144 = 0;
    }
}
