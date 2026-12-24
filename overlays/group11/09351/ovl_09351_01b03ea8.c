#include "model_particle_scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_VEC_A3(dst, src); }

typedef struct {
    s32 s00;
    s32 count;
} Cfg11F0;

extern Cfg11F0 g_targets;
extern void hellfire_explosion_sparks_update(ParticleModel *);
extern void hellfire_blast_wave_grow_update(ParticleModel *);
extern u8 g_particle_mgr[];
extern ParticleModel g_ground_burst_floor_model[];
extern ParticleScene9351 *g_scene_work;

extern void effect_color_flash_start(ColorTrack *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void particle_mgr_free(void *, void *);
extern int particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

void hellfire_meteor_impact_cb(ParticleImpactModel *a0)
{
    ParticleScene9351 *s3 = g_scene_work;
    ColorTrack *v0 = &s3->colors[1];
    ParticleShake *s0;
    BlurTrack *blur;
    ParticleModel *s5;
    s32 i;
    ParticleTarget *e;

    v0->start[0] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[2] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[0] = 0xFF;
    v0->end[1] = 0x20;
    v0->end[2] = 0x20;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 0x14);

    blur = &s3->impactBlur;
    blur->start = 100;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    effect_screen_blur_start(blur, 100);

    s0 = &s3->shakes[1];
    effect_screen_shake_start(s0, 0x30);
    s0->curve[0][0] = 4.0f;
    s0->curve[0][1] = 2.0f;
    s0->curve[0][2] = 0;
    s0->curve[1][0] = 4.0f;
    s0->curve[1][1] = 2.0f;
    s0->curve[1][2] = 0;
    s0->flags |= 3;

    {
        void *s2 = g_particle_mgr;
        ParticleModel *s1 = g_ground_burst_floor_model;
        particle_mgr_free(s2, s1);

        s5 = s1 - 7;
        particle_mgr_start(s2, s5, 5, 0, 0, 0, 0.120000005f);
        COPY_VEC(s5->position, a0->target);
        s5->heading = s3->heading;
        s5->update = hellfire_explosion_sparks_update;

        s5 = s1 - 9;
        particle_mgr_start(s2, s5, 3, 0, 0, 0, 0.10800001f);
        COPY_VEC(s5->position, a0->target);
        s5->heading = s3->heading;
        s5->update = hellfire_blast_wave_grow_update;
    }

    e = s3->targets;
    for (i = 0; i < g_targets.count; i++, e++) {
        e->slowRotation = 1;
    }
}
