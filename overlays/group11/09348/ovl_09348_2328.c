#include "particle_part_scene.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

extern PartScene9348 *g_scene_work;
extern int g_raised_intro_particle_scenes[];
extern u8 g_eruption_intro_sound_cmds[];
extern void ifrit_summon_emblem_lift_cb(P8PObj *);

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);

void ifrit_summon_eruption_intro_start(void)
{
    PartScene9348 *s;
    int id;
    float half;
    float opacity;
    int found;
    int i;
    int *p;
    float y;
    float base_y;
    P8PObj *part;
    BlurTrack *firstBlur;
    BlurTrack *secondBlur;
    ParticleShake *p15C8;

    s = g_scene_work;
    s->liftVelocity = 0.0f;
    id = MsGetBattleScene();
    found = -1;
    i = 0;
    p = g_raised_intro_particle_scenes;
    while (*p != -1) {
        if (*p == id) {
            found = i;
            break;
        }
        p++;
        i++;
    }

    y = s->vec1580[1];
    if (found != -1) base_y = y - 0.2f; else base_y = y;

    part = &s->parts.objects[0];
    particle_mgr_start(g_particle_mgr_cfg0, part, 0, 0.035f, 0, 0, 0);
    MMI_COPY_VEC_A3(part->trans.f, s->vec1580);
    part->trans.f[1] -= 12.0f;
    part->rot.v.y = s->f1840;
    part->offset.v.x = -0.5f;
    part->on_tick = ifrit_summon_emblem_lift_cb;

    part = &s->parts.objects[2];
    particle_mgr_start(g_particle_mgr_cfg0, part, 2, 0.003f, 0x98, 0, 0);
    MMI_COPY_VEC_A3(part->trans.f, s->vec1580);
    part->rot.v.y = s->f1840;
    part->trans.f[1] = base_y - 0.2f;

    part = &s->parts.objects[1];
    particle_mgr_start(g_particle_mgr_cfg0, part, 1, 0.035f, 0x66, 0, 0);
    MMI_COPY_VEC_A3(part->trans.f, s->vec1580);

    effect_sound_seq_init(s->buf1800, g_tex_se_oef2_data, g_eruption_intro_sound_cmds);
    half = 0.5f;
    part->rot.v.y = s->f1840;
    part->attachment = s->buf1800;
    part->trans.f[1] = base_y - half;
    opacity = -0.7f;
    part->offset.v.x = opacity;
    effect_screen_fade_gray_start(s->buf1630, 1.0f, half, 0x1E, 0);

    firstBlur = &s->blurs[0];
    firstBlur->start = 0x50;
    s->blurs[0].onFinish = 0;
    firstBlur->end = 0;
    firstBlur->delay = 0x89;
    effect_screen_blur_start(firstBlur, 0x1C);

    secondBlur = &s->blurs[1];
    secondBlur->start = 0x50;
    secondBlur->delay = 0xCC;
    s->blurs[1].onFinish = 0;
    secondBlur->end = 0x28;
    effect_screen_blur_start(secondBlur, 0x4C);

    p15C8 = &s->shakes[0];
    effect_screen_shake_start(p15C8, 0x4C);
    p15C8->curve[0][0] = 1.0f;
    p15C8->curve[0][1] = 1.0f;
    p15C8->curve[0][2] = 0.0f;
    p15C8->curve[1][0] = 4.0f;
    p15C8->curve[1][1] = 4.0f;
    p15C8->curve[1][2] = 0.0f;
    p15C8->delay = 0xCC;
    p15C8->flags |= 3;
}
