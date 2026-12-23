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

static inline void lerp_vec(Vec4 *dst, Vec4 *a, Vec4 *b, float t) {
    Vec4 tmp;
    float *pt = &tmp.x;
    float *pb = &b->x;
    float *pa = &a->x;
    float s = 1.0f - t;
    s32 i;
    for (i = 2; i >= 0; i--) {
        *pt++ = *pa++ * s + *pb++ * t;
    }
    tmp.w = 1.0f;
    copy_vec(dst, &tmp);
}

typedef struct {
    u8 pad00[0x1B50];
    u8 f1B50[0x40]; /* 0x1B50 */
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 pad1BB0[0x60];
    Vec4 v1C10;     /* 0x1C10 */
    u8 pad1C20[0x10];
    Vec4 v1C30;     /* 0x1C30 */
    u8 pad1C40[0x1D0];
    u8 f1E10[0x100];/* 0x1E10 */
    u8 pad1F10[0x18];
    s32 w1F28;      /* 0x1F28 */
} Ovl09494Work_09494_3188;

extern Ovl09494Work_09494_3188 *g_scene_work;
extern u8 g_return_blend_curve[];
extern u8 g_return_pitch_curve[];

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern float float_table_sample_smooth(void *, s32, s32, float);
extern float angle_table_sample_smooth(void *, s32, s32, float);

void blitz_ace_uw_landing_start(void) {
    Ovl09494Work_09494_3188 *w = g_scene_work;

    copy_vec(&w->v1BA0, &w->v1C10);
    effect_screen_fade_gray_start(w->f1E10, 30, 60, 0.5f, 1.0f);
}

void blitz_ace_uw_return_start(void) {
    Ovl09494Work_09494_3188 *w = g_scene_work;

    copy_vec(&w->v1C30, &w->v1BA0);
    w->v1C30.y = w->v1C10.y - 80.0f;
    wrap_angle(&w->v1B90.x, 3.1415927f);
    w->w1F28 = 60;
}

void blitz_ace_uw_return_update(void) {
    Ovl09494Work_09494_3188 *w = g_scene_work;

    if (w->w1F28 > 0) {
        float t;
        float a;
        w->w1F28--;
        t = (float)w->w1F28 / 60.0f;
        t = float_table_sample_smooth(g_return_blend_curve, 8, 1, t * 8.0f);
        lerp_vec(&w->v1BA0, &w->v1C10, &w->v1C30, t);
        a = (float)w->w1F28 / 60.0f;
        a = angle_table_sample_smooth(g_return_pitch_curve, 12, 1, a * 12.0f);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        w->v1B90.x = a;
        effect_target_make_scale_rot_mtx(-1, w->f1B50, &w->v1B90);
        if (w->w1F28 == 0) {
            effect_screen_fade_gray_start(w->f1E10, 30, 0, 0.5f, 1.0f);
        }
    }
}
