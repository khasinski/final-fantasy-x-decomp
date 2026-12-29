#include "shared/particle_part_scene.h"
#include "shared/draw/screen/screen_projection.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"
extern u8 g_particle_mgr_cfg2;
extern PartScene9348 *g_scene_work;

extern void Ch_Vu1SetClipmode(void *, int);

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
    ScreenProjection *zoom;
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

    zoom = (ScreenProjection *)s->buf16C0;
    zoom->rgba[0] = 0x80;
    zoom->rgba[1] = 0x80;
    zoom->rgba[2] = 0x80;
    zoom->rgba[3] = 0x40;
    zoom->mode = 2;
    zoom->actor = -1;
    zoom->target = 0x5C;
    zoom->w110 = 0x76;
    zoom->params[0] = 0.0f;
    zoom->params[1] = 0.05f;
    zoom->params[2] = 0.0f;
    effect_zoom_blur_start(zoom, 48);

    effect_screen_fade_gray_start(s->buf1630, 0.5f, 1.0f, 16, 180);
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
