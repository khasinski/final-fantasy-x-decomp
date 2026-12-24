#include "particle_part_scene.h"

#include "vector_ops.h"
extern u8 g_particle_mgr_cfg2;
extern PartScene9348 *g_scene_work;

extern void Ch_Vu1SetClipmode(void *, int);
extern void *effect_target_get_weapon_handle(int, int);
extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_zoom_blur_start(void *, int);

void ifrit_summon_drop_prepare(void) {
    PartScene9348 *s = g_scene_work;
    float y;
    s->vec14E0[0] = s->vec1540[0];
    y = s->vec1570[1] - 120.0f;
    s->vec1540[1] = y;
    s->vec1560[1] = y;
    s->vec14E0[1] = y;
}

void ifrit_summon_drop_step(void) {
    PartScene9348 *s = g_scene_work;
    float y = s->vec1540[1] + 1.5f;
    s->vec1540[1] = y;
    s->vec1560[1] += 1.5f;
    s->vec14E0[1] = y;
}

void ifrit_summon_landing_impact_start(void) {
    PartScene9348 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[7];
    BlurTrack *blur;
    ParticleShake *wave;
    u8 *p;
    float y;

    particle_mgr_start(&g_particle_mgr_cfg2, obj, 2, 0.3f, 21, 0, 0);
    copy_vec(obj->trans.f, s->vec1570);
    *(obj->rot.f + 1) = s->f1840;
    *(obj->trans.f + 1) -= 2.0f;

    blur = &s->blurs[1];
    s->blurs[1].onFinish = 0;
    blur->start = 40;
    blur->end = 0;
    blur->delay = 50;
    s->vec1560[1] = s->vec1570[1];
    y = s->vec1570[1] - 9.0f;
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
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

    p = s->buf16C0;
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

    effect_screen_fade_gray_start(s->buf1630, 16, 180, 0.5f, 1.0f);
}

void ifrit_summon_yuna_ground_snap(void) {
    PartScene9348 *s = g_scene_work;
    float y = s->vec1570[1];
    s->vec1540[1] = y;
    s->vec14E0[1] = y;
}

void ifrit_summon_staff_clip_on(void) {
    Ch_Vu1SetClipmode(effect_target_get_weapon_handle(0, 0), 1);
}

void ifrit_summon_staff_clip_off(void) {
    Ch_Vu1SetClipmode(effect_target_get_weapon_handle(0, 0), 0);
}
