#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/math/vector_ops.h"
#include "scene_resources.h"

extern PartScene9612 *g_scene_work;
extern u8 g_eruption_intro_sound_cmds[];

P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
void effect_sound_seq_init(P8SoundSequence *, void *, void *);
void effect_screen_fade_gray_start(P8Fade *, int, float, float, int);
void effect_screen_blur_start(BlurTrack *, s32);
void effect_screen_shake_start(ParticleShake *, s32);

void dark_ifrit_summon_eruption_intro_start(void) {
    PartScene9612 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[2];
    BlurTrack *blur;
    ParticleShake *shake;

    s->w1804 = 0;
    particle_mgr_start(g_particle_mgr_cfg0, obj, 2, 0.003f, 50, 0, 0);
    copy_vec(obj->trans.f, s->eruption);
    obj->rot.v.y = s->yaw;
    obj->trans.f[1] -= 0.2f;

    obj = &s->parts.objects[1];
    particle_mgr_start(g_particle_mgr_cfg0, obj, 1, 0.035f, 0, 0, 0);
    copy_vec(obj->trans.f, s->eruption);
    effect_sound_seq_init(&s->sound, g_tex_se_oef2_data, g_eruption_intro_sound_cmds);
    obj->attachment = &s->sound;
    obj->rot.v.y = s->yaw;
    obj->trans.f[1] -= 0.5f;
    obj->offset.v.x = -0.7f;
    effect_screen_fade_gray_start(&s->fade, 30, 1.0f, 0.5f, 0);

    blur = &s->blurs[0];
    blur->onFinish = 0;
    blur->start = 80;
    blur->delay = 35;
    blur->end = 0;
    effect_screen_blur_start(blur, 28);

    blur = &s->blurs[1];
    blur->onFinish = 0;
    blur->start = 80;
    blur->delay = 102;
    blur->end = 40;
    effect_screen_blur_start(blur, 76);

    shake = &s->shakes[0];
    effect_screen_shake_start(shake, 76);
    shake->curve[0][1] = shake->curve[0][0] = 1.0f;
    shake->delay = 102;
    shake->flags |= 3;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][2] = 0.0f;
    shake->curve[1][1] = 4.0f;
    shake->curve[0][2] = 0.0f;
}
