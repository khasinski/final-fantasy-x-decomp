#include "model_trail.h"

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

extern CompactFadeScene *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void bahamut_summon_draw_fading_model(void);

void bahamut_summon_descent_spin_step(void) {
    CompactFadeScene *scene = g_scene_work;
    s32 i;

    scene->velocity[1] -= scene->target[1];
    wrap_angle(&scene->angles[1], scene->velocity[1]);

    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    scene->position[1] += 15.0f;

    {
        ModelTrail *p = scene->set.trails;
        for (i = 3; i >= 0; i--, p++) {
            if (p->startColor.rgba[3] < 24) {
                p->startColor.rgba[3]++;
            }
        }
    }
}

void bahamut_summon_fading_model_task(void) {
    CompactFadeScene *scene = g_scene_work;

    if (scene->set.fadeFrames > 0) {
        scene->set.fadeFrames--;
    }
    bahamut_summon_draw_fading_model();
}
