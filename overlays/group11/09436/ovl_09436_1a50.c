#include "effect_script.h"
#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *g_scene_work;

extern float curve_blend_5pt(float, float, float, float, float, float);
extern float angle_unwrap_signed(float, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void energy_rain_charge_orb_start(void);

void energy_rain_backflip_step(EffectScript *a0) {
    u8 *s = g_scene_work;
    s32 rem;
    float t;
    float *p0;
    float *p1;
    float *dst;
    float ang;
    s32 i;

    if (*(s32 *)(s + 0x54B4) > 0) {
        *(s32 *)(s + 0x54B4) -= 1;
    }

    t = (float)*(s32 *)(s + 0x54B4) / (float)*(s32 *)(s + 0x54B8);
    p1 = (float *)(s + 0xFA0);
    dst = (float *)(s + 0xF60);
    p0 = (float *)(s + 0xF90);
    for (i = 0; i < 3; i++) {
        float diff = p1[i] - p0[i];
        dst[i] = p0[i] + curve_blend_5pt(diff, diff * 1.01f, diff * 1.5f, diff, 0.0f, t);
    }

    ang = angle_unwrap_signed(*(float *)(s + 0xF54), *(float *)(s + 0xFB4)) * (1.0f - t) + *(float *)(s + 0xF54) * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(float *)(s + 0xF54) = ang;

    effect_target_make_scale_rot_mtx(-1, s + 0xD10, s + 0xF50);

    if (*(s32 *)(s + 0x54B4) == 10) {
        energy_rain_charge_orb_start();
    }
    if (*(s32 *)(s + 0x54B4) <= 0) {
        copy_vec(dst, p1);
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}
