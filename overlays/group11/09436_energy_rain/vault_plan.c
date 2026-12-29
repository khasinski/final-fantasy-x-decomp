#include "vu0.h"
#include "scene.h"
#include "shared/draw/vu0_overlay.h"

extern void effect_target_get_opt_pos(s32, s32, float *);
extern float vec3_distance(float *, float *);

void energy_rain_plan_vault(void)
{
    EnergyRainWork *w = g_scene_work;
    float *from = w->approachEnd.f;
    float *to = w->vaultEnd.f;
    float *step;
    s32 n;
    float inv;

    effect_target_get_opt_pos(w->target, 1, to);
    w->vaultEnd.f[1] += 5.0f;
    n = (s32)(vec3_distance(from, to) * 0.5f);
    if (n <= 8) {
        n = 9;
    }
    if (n >= 16) {
        n = 15;
    }
    step = w->vaultStep.f;
    OVL_SUB_XYZ_SRC_FIRST(step, to, from);

    inv = 1.0f / (float)n;
    OVL_SCALE_XYZ_V1(step, step, inv);

    w->vaultFrames = n;
    w->vaultStep.f[3] = 0.0f;
}
