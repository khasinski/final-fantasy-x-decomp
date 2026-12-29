#include "shared/particle/model_particle_scene.h"
#include "vu0.h"

extern ParticleObjectConfig g_targets;
extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

void effect_target_set_damage_motion(int idx, int motion);
extern ParticleModel *particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
void effect_color_flash_start(ColorTrack *track, int frames);
void effect_screen_blur_start(BlurTrack *track, int frames);
void effect_screen_shake_start(ParticleShake *track, int frames);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void hellfire_ground_burst_start(void)
{
    ParticleScene9607 *w = g_scene_work;
    ColorTrack *f;
    BlurTrack *blur;
    ParticleShake *sh;
    ParticleModel *s;
    int i;

    f = &w->colors[0];
    f->start[2] = 0xFF;
    f->start[1] = 0xFF;
    f->start[0] = 0xFF;
    f->start[3] = 0x80;
    f->end[0] = 0xFF;
    f->end[1] = 0xFF;
    f->end[2] = 0xFF;
    f->end[3] = 0;
    f->delay = 0;
    f->blend = 0x48;
    f->fix = 0;
    effect_color_flash_start(f, 0x10);

    blur = &w->phaseBlur;
    blur->start = 0x64;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    effect_screen_blur_start(blur, 0x64);

    sh = &w->shakes[0];
    effect_screen_shake_start(sh, 0x30);
    sh->flags |= 3;
    sh->curve[0][0] = 4.0f;
    sh->curve[0][1] = 2.0f;
    sh->curve[1][0] = 4.0f;
    sh->curve[1][1] = 2.0f;
    sh->curve[1][2] = 0;
    sh->curve[0][2] = 0;

    s = &w->sourceModel;
    particle_mgr_start(g_particle_mgr, s, 5, 0.15f, 0, 0, 0);
    {
        float *p = s->position;
        copy_vec(p, w->ground);
        s->heading = w->heading;
        s->position[1] -= 60.0f;
        copy_vec(w->origin, p);
    }

    s = &w->groundModel;
    particle_mgr_start(g_particle_mgr, s, 4, 0.5f, 0, 0, 0);
    {
        float *p = s->position;
        MMI_COPY_VEC_A3(p, w->ground);
    }
    s->heading = w->heading;
    s->position[1] -= 20.0f;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_damage_motion(i, 6);
    }
}
