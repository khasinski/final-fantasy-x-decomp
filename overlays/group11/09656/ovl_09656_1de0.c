#include "model_particle_scene.h"
#include "vu0.h"

static __inline__ void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern ParticleScene9607 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_zoom_blur_start(Burst *, int);

void dark_hellfire_short_rear_stance_start(void) {
    ParticleScene9607 *s = g_scene_work;
    ParticleShake *s0;
    Burst *impact;
    float f;

    s->facing[0] = 0.0f;
    f = s->heading - 0.52359879f;
    if (f > 3.1415927f) {
        f -= 6.2831855f;
    } else if (f < -3.1415927f) {
        f += 6.2831855f;
    }
    s->facing[2] = 0.0f;
    s->facing[1] = f;
    effect_target_make_scale_rot_mtx(-1, s->transform, &s->facing[0]);
    copy_vec(s->source, s->offsetPoint);

    s0 = &s->shakes[0];
    effect_screen_shake_start(s0, 0x65);
    s0->curve[0][0] = 1.5f;
    s0->curve[0][1] = 0.0f;
    s0->curve[0][2] = 1.0f;
    s0->curve[1][0] = 1.5f;
    s0->curve[1][1] = 0.0f;
    s0->curve[1][2] = 1.0f;
    s0->delay = 0x28;
    s0->flags |= 3;

    impact = &s->impact;
    SetImpactBurst(impact, 40);
    effect_zoom_blur_start(impact, 0x50);
}
