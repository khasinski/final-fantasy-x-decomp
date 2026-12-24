#include "scene.h"

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void bahamut_summon_draw_fading_model(void);

void bahamut_summon_descent_spin_step(void) {
    DarkBahamutWork *w = g_scene_work;
    s32 i;

    w->velocity[1] -= w->target[1];
    wrap_angle(&w->angles[1], w->velocity[1]);

    effect_target_make_scale_rot_mtx(-1, w->model, w->angles);
    w->position[1] += 15.0f;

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
    DarkBahamutWork *w = g_scene_work;

    if (w->set.fadeFrames > 0) {
        w->set.fadeFrames--;
    }
    bahamut_summon_draw_fading_model();
}
