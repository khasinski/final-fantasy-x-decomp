#include "particle_part_scene.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern PartScene9612 *g_scene_work;
extern u8 g_eruption_intro_sound_cmds[];

P8PObj *particle_mgr_start(void *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_sound_seq_init(P8SoundSequence *, void *, void *);
void effect_screen_fade_gray_start(P8Fade *, int, float, float, int);
void effect_screen_blur_start(BlurTrack *, s32);
void effect_screen_shake_start(ParticleShake *, s32);

void dark_ifrit_summon_eruption_intro_start(void) {
    PartScene9612 *s1 = g_scene_work;
    P8PObj *s4 = &s1->parts.objects[2];
    BlurTrack *v1;
    ParticleShake *s0;

    s1->w1804 = 0;
    particle_mgr_start(g_particle_mgr_cfg0, s4, 2, 50, 0, 0, 0.003f);
    copy_vec(s4->trans.f, s1->eruption);
    s4->rot.v.y = s1->yaw;
    s4->trans.f[1] -= 0.2f;

    s4 = &s1->parts.objects[1];
    particle_mgr_start(g_particle_mgr_cfg0, s4, 1, 0, 0, 0, 0.035f);
    copy_vec(s4->trans.f, s1->eruption);
    effect_sound_seq_init(&s1->sound, g_tex_se_oef2_data, g_eruption_intro_sound_cmds);
    s4->attachment = &s1->sound;
    s4->rot.v.y = s1->yaw;
    s4->trans.f[1] -= 0.5f;
    s4->offset.v.x = -0.7f;
    effect_screen_fade_gray_start(&s1->fade, 30, 1.0f, 0.5f, 0);

    v1 = &s1->blurs[0];
    v1->onFinish = 0;
    v1->start = 80;
    v1->delay = 35;
    v1->end = 0;
    effect_screen_blur_start(v1, 28);

    v1 = &s1->blurs[1];
    v1->onFinish = 0;
    v1->start = 80;
    v1->delay = 102;
    v1->end = 40;
    effect_screen_blur_start(v1, 76);

    s0 = &s1->shakes[0];
    effect_screen_shake_start(s0, 76);
    s0->curve[0][1] = s0->curve[0][0] = 1.0f;
    s0->delay = 102;
    s0->flags |= 3;
    s0->curve[1][0] = 4.0f;
    s0->curve[1][2] = 0.0f;
    s0->curve[1][1] = 4.0f;
    s0->curve[0][2] = 0.0f;
}
