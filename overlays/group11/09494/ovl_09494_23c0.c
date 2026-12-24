#include "common.h"

#include "vector_ops.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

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
    Vec4 v1C20;     /* 0x1C20 */
    Vec4 v1C30;     /* 0x1C30 */
    Vec4 v1C40;     /* 0x1C40 */
    u8 pad1C50[0x2D0];
    int w1F20;      /* 0x1F20 */
} Ovl09494Work_09494_23c0;

extern Ovl09494Work_09494_23c0 *g_scene_work;
extern void effect_target_make_scale_rot_mtx(int, void *, void *);

void blitz_ace_uw_ascend_update(void)
{
    Ovl09494Work_09494_23c0 *w = g_scene_work;
    float t;

    if (w->w1F20 > 0) {
        w->w1F20--;
        t = (float)w->w1F20 / 30.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->v1BA0, &w->v1C40, &w->v1C30, t);
}

void blitz_ace_uw_reset_pose(void)
{
    Ovl09494Work_09494_23c0 *w = g_scene_work;

    w->v1B90.x = 0.0f;
    effect_target_make_scale_rot_mtx(-1, w->f1B50, &w->v1B90);
    copy_vec(&w->v1BA0, &w->v1C10);
}
