#include "model_trail.h"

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
    u8 pad00[0x980];
    u8 f980[0xC0]; /* 0x980 */
    Vec4 vA40;     /* 0xA40 */
    Vec4 vA50;     /* 0xA50 */
    u8 padA60[0x24];
    float fA84;    /* 0xA84 */
    u8 padA88[0xC];
    float fA94;    /* 0xA94 */
    u8 padA98[0x3E8];
    ModelTrailSet set;
} Ovl09631Work_09631_2c88;

extern Ovl09631Work_09631_2c88 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void bahamut_summon_draw_fading_model(void);

void bahamut_summon_descent_spin_step(void) {
    Ovl09631Work_09631_2c88 *w = g_scene_work;
    s32 i;

    w->fA84 -= w->fA94;
    wrap_angle(&w->vA40.y, w->fA84);

    effect_target_make_scale_rot_mtx(-1, w->f980, &w->vA40);
    w->vA50.y += 15.0f;

    {
        ModelTrail *p = w->set.trails;
        for (i = 3; i >= 0; i--, p++) {
            if (p->startColor.rgba[3] < 24) {
                p->startColor.rgba[3]++;
            }
        }
    }
}

void bahamut_summon_fading_model_task(void) {
    Ovl09631Work_09631_2c88 *w = g_scene_work;

    if (w->set.fadeFrames > 0) {
        w->set.fadeFrames--;
    }
    bahamut_summon_draw_fading_model();
}
