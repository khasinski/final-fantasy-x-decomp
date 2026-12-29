#include "shared/script/effect_script.h"
#include "common.h"
#include "shared/math/vector_ops.h"
#include "scene.h"

extern void energy_rain_charge_orb_start(void);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float angle_unwrap_signed(float, float);

void energy_rain_uw_swim_back_step(EffectScript *script)
{
    EnergyRainWork *w = g_scene_work;
    float t;
    int i;
    float ang;

    if (w->swimFrames > 0) {
        w->swimFrames--;
    }
    t = (float)w->swimFrames / (float)w->swimDuration;
    for (i = 0; i < 3; i++) {
        float d = w->swimPosition.f[i] - w->origin.f[i];
        w->casterPosition.f[i] = w->origin.f[i] + curve_blend_5pt(d, d * 0.99f, d * 1.1f, d * 0.8f, 0.0f, t);
    }
    ang = angle_unwrap_signed(w->casterRotation[1], w->swimRotation.f[1]) * (1.0f - t) + w->casterRotation[1] * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    w->casterRotation[1] = ang;
    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, w->casterRotation);
    if (w->swimFrames == 50) {
        energy_rain_charge_orb_start();
    }
    if (w->swimFrames <= 0) {
        copy_vec(&w->casterPosition, &w->swimPosition);
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
