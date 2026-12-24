#include "common.h"
#include "vector_ops.h"
#include "externs.h"
#include "scene.h"

extern float g_glide_in_frames[];

extern void effect_zoom_blur_start(ScreenProjection *, s32);

void magus_summon_reveal_sister_center(void)
{
    MagusSummonWork *w = g_scene_work;
    P8PppMgr *mgr = &g_particle_mgr;
    MagusParticle *s;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_free(mgr, &w->particles[5]);
    particle_mgr_free(mgr, &w->particles[8]);
    particle_mgr_free(mgr, &w->particles[7]);
    particle_mgr_free(mgr, &w->particles[6]);

    s = &w->particles[1];
    particle_mgr_start(mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->trans, &w->poses[2].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 12.0f;

    flash = &w->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &w->blurs[0];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[2];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->trans, &w->poses[1].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 10.0f;

    flash = &w->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &w->blurs[1];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[3];
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_start(&g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->trans, &w->poses[3].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 6.0f;

    flash = &w->flashes[0];
    flash->delay = 10;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 10);

    blur = &w->blurs[2];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x40;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 50);

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rotation[4];
    float offset[4];
    MagusSummonWork *w = g_scene_work;
    ColorTrack *flash;

    particle_mgr_start(&g_particle_mgr, &w->particles[0], 0, 0, 0, 0, 0.01f);
    copy_vec(w->particles[0].trans, &w->origin);
    w->particles[0].rot[1] = w->yaw;
    w->particles[0].trans[1] -= 0.5f;

    flash = &w->flashes[1];
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x2D);

    rotation[0] = 0.0f;
    rotation[1] = w->yaw;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(&w->poses[1].position, &w->origin);
    offset[0] = -8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rotation, &w->poses[1].position, offset);

    copy_vec(&w->poses[2].position, &w->origin);
    offset[0] = 0.0f;
    offset[2] = 13.0f;
    vec3_add_rotated_offset(rotation, &w->poses[2].position, offset);

    copy_vec(&w->poses[3].position, &w->origin);
    offset[0] = 8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rotation, &w->poses[3].position, offset);
}

void magus_summon_start_glide_in(void)
{
    float rotation[4];
    float offset[4];
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s;

    rotation[0] = 0.0f;
    rotation[1] = w->yaw;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(&w->glideStart[0], &w->poses[1].position);
    copy_vec(&w->glideEnd[0], &w->origin);
    offset[0] = -16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rotation, &w->glideEnd[0], offset);

    copy_vec(&w->glideStart[1], &w->poses[2].position);
    copy_vec(&w->glideEnd[1], &w->origin);
    offset[0] = 0.0f;
    offset[2] = -25.0f;
    vec3_add_rotated_offset(rotation, &w->glideEnd[1], offset);

    copy_vec(&w->glideStart[2], &w->poses[3].position);
    copy_vec(&w->glideEnd[2], &w->origin);
    offset[0] = 16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rotation, &w->glideEnd[2], offset);

    w->glideFrames[0] = 0x43;
    w->glideFrames[1] = 0x1C;
    w->glideFrames[2] = 0x23;

    s = &w->particles[17];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    copy_vec(s->trans, &w->glideEnd[0]);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;

    s = &w->particles[18];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    copy_vec(s->trans, &w->glideEnd[1]);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    P8Vec positions[3];
    MagusSummonWork *w = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float t;

        if (w->glideFrames[i] > 0) {
            w->glideFrames[i]--;
        }
        t = (float)w->glideFrames[i] / g_glide_in_frames[i];
        positions[i].f[0] = w->glideEnd[i].f[0] * (1.0f - t) + w->glideStart[i].f[0] * t;
        positions[i].f[1] = w->glideEnd[i].f[1];
        positions[i].f[2] = w->glideEnd[i].f[2] * (1.0f - t) + w->glideStart[i].f[2] * t;
        positions[i].f[3] = 1.0f;
    }

    copy_vec(&w->poses[1].position, &positions[0]);
    copy_vec(&w->poses[2].position, &positions[1]);
    copy_vec(&w->poses[3].position, &positions[2]);
}
