#include "group11/09348_ifrit_summon/particle_part_scene.h"

#include "shared/math/vector_ops.h"
extern u8 g_particle_mgr_cfg2;
extern PartScene9612 *g_scene_work;

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, float, float, int);
extern void effect_zoom_blur_start(Burst *, int);

void dark_ifrit_summon_drop_prepare(void) {
    PartScene9612 *s = g_scene_work;
    s->position[1] = s->origin[1] - 120.0f;
}

void dark_ifrit_summon_drop_step(void) {
    PartScene9612 *s = g_scene_work;
    s->position[1] += 1.5f;
}

void dark_ifrit_summon_landing_impact_start(void) {
    PartScene9612 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[7];
    BlurTrack *blur;
    ParticleShake *wave;
    Burst *impact;

    particle_mgr_start(&g_particle_mgr_cfg2, obj, 2, 0.3f, 21, 0, 0);
    copy_vec(obj->trans.f, s->origin);
    *(obj->rot.f + 1) = s->yaw;
    *(obj->trans.f + 1) -= 2.0f;

    blur = &s->blurs[1];
    s->blurs[1].onFinish = 0;
    blur->start = 40;
    blur->end = 0;
    blur->delay = 50;
    s->position[1] = s->origin[1];
    effect_screen_blur_start(blur, 1);

    wave = &s->shakes[1];
    effect_screen_shake_start(wave, 25);
    wave->flags |= 3;
    wave->delay = 22;
    wave->curve[0][0] = 1.0f;
    wave->curve[0][1] = 1.0f;
    wave->curve[1][0] = 4.0f;
    wave->curve[1][2] = 0.0f;
    wave->curve[1][1] = 4.0f;
    wave->curve[0][2] = 0.0f;

    impact = &s->impact;
    impact->color[0] = 0x80;
    impact->color[1] = 0x80;
    impact->color[2] = 0x80;
    impact->color[3] = 0x40;
    impact->mode = 2;
    impact->target = -1;
    impact->phase = 0x5C;
    impact->timer = 0x76;
    impact->start = 0.0f;
    impact->scale = 0.05f;
    impact->end = 0.0f;
    effect_zoom_blur_start(impact, 48);

    effect_screen_fade_gray_start(&s->fade, 16, 0.5f, 1.0f, 180);
}
