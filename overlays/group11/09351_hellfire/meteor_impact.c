#include "shared/particle/model_particle_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"

extern P8Targets g_targets;
extern void hellfire_explosion_sparks_update(ParticleModel *);
extern void hellfire_blast_wave_grow_update(ParticleModel *);
extern u8 g_particle_mgr[];
extern ParticleModel g_ground_burst_floor_model[];
extern ParticleScene9351 *g_scene_work;


void hellfire_meteor_impact_cb(ParticleImpactModel *meteor)
{
    ParticleScene9351 *scene = g_scene_work;
    ColorTrack *flash = &scene->colors[1];
    ParticleShake *shake;
    BlurTrack *blur;
    ParticleModel *model;
    s32 i;
    ParticleTarget *target;

    flash->start[0] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[2] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[0] = 0xFF;
    flash->end[1] = 0x20;
    flash->end[2] = 0x20;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);

    blur = &scene->impactBlur;
    blur->start = 100;
    blur->delay = 3;
    blur->onFinish = 0;
    blur->end = 0;
    effect_screen_blur_start(blur, 100);

    shake = &scene->shakes[1];
    effect_screen_shake_start(shake, 0x30);
    shake->curve[0][0] = 4.0f;
    shake->curve[0][1] = 2.0f;
    shake->curve[0][2] = 0;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->curve[1][2] = 0;
    shake->flags |= 3;

    {
        void *mgr = g_particle_mgr;
        ParticleModel *floorModel = g_ground_burst_floor_model;
        particle_mgr_free(mgr, floorModel);

        model = floorModel - 7;
        particle_mgr_start(mgr, model, 5, 0.120000005f, 0, 0, 0);
        copy_vec(model->position, meteor->target);
        model->heading = scene->heading;
        model->update = hellfire_explosion_sparks_update;

        model = floorModel - 9;
        particle_mgr_start(mgr, model, 3, 0.10800001f, 0, 0, 0);
        copy_vec(model->position, meteor->target);
        model->heading = scene->heading;
        model->update = hellfire_blast_wave_grow_update;
    }

    target = scene->targets;
    for (i = 0; i < g_targets.count; i++, target++) {
        target->slowRotation = 1;
    }
}
