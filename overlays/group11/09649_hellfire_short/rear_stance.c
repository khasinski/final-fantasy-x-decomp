#include "shared/particle/model_particle_scene.h"
#include "vu0.h"
#include "shared/math/effect_interpolation.h"

extern ParticleScene9649 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_screen_shake_start(void *, int);
extern void effect_zoom_blur_start(void *, int);

void hellfire_short_rear_stance_start(void) {
    ParticleScene9649 *s = g_scene_work;
    ParticleShake *shake;
    Burst *impact;

    s->facing[0] = 0.0f;
    s->facing[1] = s->heading;
    s->facing[2] = 0.0f;
    wrap_angle(&s->facing[1], -0.52359879f);
    effect_target_make_scale_rot_mtx(-1, s->transform, &s->facing[0]);
    copy_vec(s->transform[3], s->rear);

    shake = &s->shakes[0];
    effect_screen_shake_start(shake, 0x65);
    shake->curve[0][0] = 1.5f;
    shake->curve[0][1] = 0.0f;
    shake->curve[0][2] = 1.0f;
    shake->curve[1][0] = 1.5f;
    shake->curve[1][1] = 0.0f;
    shake->curve[1][2] = 1.0f;
    shake->delay = 0x28;
    shake->flags |= 3;

    impact = &s->impact;
    SetImpactBurst(impact, 0x28);
    effect_zoom_blur_start(impact, 0x50);
}
