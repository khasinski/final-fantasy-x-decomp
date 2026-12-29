#include "shared/script/effect_script.h"
#include "common.h"
#include "scene.h"
#include "shared/math/vector_ops.h"

extern float curve_blend_5pt(float, float, float, float, float, float);
extern float angle_unwrap_signed(float, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void energy_rain_charge_orb_start(void);

void energy_rain_backflip_step(EffectScript *vm) {
    EnergyRainWork *w = g_scene_work;
    s32 rem;
    float t;
    float *start_pos;
    float *end_pos;
    float *dst;
    float ang;
    s32 i;

    if (w->backflipFrames > 0) {
        w->backflipFrames -= 1;
    }

    t = (float)w->backflipFrames / (float)w->backflipDuration;
    end_pos = w->backflipEnd.f;
    dst = w->casterPosition.f;
    start_pos = w->vaultEnd.f;
    for (i = 0; i < 3; i++) {
        float diff = end_pos[i] - start_pos[i];
        dst[i] = start_pos[i] + curve_blend_5pt(diff, diff * 1.01f, diff * 1.5f, diff, 0.0f, t);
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
        copy_vec(dst, end_pos);
        vm->state = EFFECT_SCRIPT_RUNNING;
    }
}
