#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/math/effect_interpolation.h"

extern ParticleScene9607 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_zoom_blur_start(Burst *, int);

void dark_hellfire_short_rear_stance_start(void) {
    ParticleScene9607 *scene = g_scene_work;
    ParticleShake *shake;
    Burst *impact;
    float heading;

    scene->facing[0] = 0.0f;
    heading = wrapped_angle(scene->heading - 0.52359879f);
    scene->facing[2] = 0.0f;
    scene->facing[1] = heading;
    effect_target_make_scale_rot_mtx(-1, scene->transform, &scene->facing[0]);
    copy_vec(scene->source, scene->offsetPoint);

    shake = &scene->shakes[0];
    effect_screen_shake_start(shake, 0x65);
    shake->curve[0][0] = 1.5f;
    shake->curve[0][1] = 0.0f;
    shake->curve[0][2] = 1.0f;
    shake->curve[1][0] = 1.5f;
    shake->curve[1][1] = 0.0f;
    shake->curve[1][2] = 1.0f;
    shake->delay = 0x28;
    shake->flags |= 3;

    impact = &scene->impact;
    SetImpactBurst(impact, 40);
    effect_zoom_blur_start(impact, 0x50);
}
