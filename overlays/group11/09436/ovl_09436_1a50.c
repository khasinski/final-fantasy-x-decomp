#include "effect_script.h"
#include "common.h"
#include "scene.h"
#include "vector_ops.h"

extern float curve_blend_5pt(float, float, float, float, float, float);
extern float angle_unwrap_signed(float, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void energy_rain_charge_orb_start(void);

void energy_rain_backflip_step(EffectScript *a0) {
    EnergyRainWork *w = g_scene_work;
    s32 rem;
    float t;
    float *p0;
    float *p1;
    float *dst;
    float ang;
    s32 i;

    if (w->backflipFrames > 0) {
        w->backflipFrames -= 1;
    }

    t = (float)w->backflipFrames / (float)w->backflipDuration;
    p1 = w->backflipEnd.f;
    dst = w->casterPosition.f;
    p0 = w->vaultEnd.f;
    for (i = 0; i < 3; i++) {
        float diff = p1[i] - p0[i];
        dst[i] = p0[i] + curve_blend_5pt(diff, diff * 1.01f, diff * 1.5f, diff, 0.0f, t);
    }

    ang = angle_unwrap_signed(w->casterRotation.f[1], w->backflipRotation.f[1]) * (1.0f - t) + w->casterRotation.f[1] * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    w->casterRotation.f[1] = ang;

    effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);

    if (w->backflipFrames == 10) {
        energy_rain_charge_orb_start();
    }
    if (w->backflipFrames <= 0) {
        copy_vec(dst, p1);
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}
