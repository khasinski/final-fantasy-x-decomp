#include "vu0.h"
#include "effect_script.h"
#include "common.h"

typedef struct {
    u8 pad00[0xD10];
    u8 fD10[0x240];
    float fF50[4];
    float fF60[4];
    float fF70[4];
    u8 padF80[0x20];
    float fFA0[4];
    float fFB0[4];
    u8 padFC0[0x4760];
    int w5720;
    int w5724;
} Ovl09493Work_13a0;

extern Ovl09493Work_13a0 *g_scene_work;

extern void energy_rain_charge_orb_start(void);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float angle_unwrap_signed(float, float);

void energy_rain_uw_swim_back_step(EffectScript *arg)
{
    Ovl09493Work_13a0 *s2 = g_scene_work;
    float t;
    int i;
    float ang;

    if (s2->w5720 > 0) {
        s2->w5720 -= 1;
    }
    t = (float)s2->w5720 / (float)s2->w5724;
    for (i = 0; i < 3; i++) {
        float d = s2->fFA0[i] - s2->fF70[i];
        s2->fF60[i] = s2->fF70[i] + curve_blend_5pt(d, d * 0.99f, d * 1.1f, d * 0.8f, 0.0f, t);
    }
    ang = angle_unwrap_signed(s2->fF50[1], s2->fFB0[1]) * (1.0f - t) + s2->fF50[1] * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s2->fF50[1] = ang;
    effect_target_make_scale_rot_mtx(-1, s2->fD10, s2->fF50);
    if (s2->w5720 == 50) {
        energy_rain_charge_orb_start();
    }
    if (s2->w5720 <= 0) {
        MMI_COPY_VEC_A3(s2->fF60, s2->fFA0);
        arg->state = EFFECT_SCRIPT_RUNNING;
    }
}
