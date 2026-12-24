#include "particle_part_scene.h"

#include "vector_ops.h"
extern u8 g_particle_mgr_cfg2;
extern PartScene9612 *g_scene_work;

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_zoom_blur_start(void *, int);

void dark_ifrit_summon_drop_prepare(void) {
    PartScene9612 *s = g_scene_work;
    s->vec1500[1] = s->vec1510[1] - 120.0f;
}

void dark_ifrit_summon_drop_step(void) {
    PartScene9612 *s = g_scene_work;
    s->vec1500[1] += 1.5f;
}

void dark_ifrit_summon_landing_impact_start(void) {
    PartScene9612 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[7];
    BlurTrack *blur;
    ParticleShake *wave;
    u8 *p;

    particle_mgr_start(&g_particle_mgr_cfg2, obj, 2, 21, 0, 0, 0.3f);
    copy_vec(obj->trans.f, s->vec1510);
    *(obj->rot.f + 1) = s->f1800;
    *(obj->trans.f + 1) -= 2.0f;

    blur = &s->blurs[1];
    s->blurs[1].onFinish = 0;
    blur->start = 40;
    blur->end = 0;
    blur->delay = 50;
    s->vec1500[1] = s->vec1510[1];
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

    p = s->buf1680;
    p[0xF0] = 0x80;
    p[0xF1] = 0x80;
    p[0xF2] = 0x80;
    p[0xF3] = 0x40;
    *(u16 *)(p + 0x124) = 2;
    *(int *)(p + 0x11C) = -1;
    *(int *)(p + 0x120) = 0x5C;
    *(int *)(p + 0x110) = 0x76;
    *(float *)(p + 0xF8) = 0.0f;
    *(float *)(p + 0xFC) = 0.05f;
    *(float *)(p + 0x100) = 0.0f;
    effect_zoom_blur_start(p, 48);

    effect_screen_fade_gray_start(s->buf15D0, 16, 180, 0.5f, 1.0f);
}
