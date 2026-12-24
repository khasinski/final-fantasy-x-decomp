#include "scene.h"
#include "effect_script.h"
#include "vu0.h"

extern float g_glide_in_frames[];
extern P8PppMgr g_particle_mgr;
extern MagusWork *g_scene_work;

void magus_summon_set_back_color(int red, int green, int blue);
void effect_target_set_org_mtx_scale(int idx, float scale);
void effect_target_make_scale_rot_mtx(int, P8Mtx *, float *);
void effect_get_saved_back_color(int *out);
void particle_mgr_start(P8PppMgr *, void *, int, int, int, int, float);
void particle_mgr_free(P8PppMgr *, void *);
void vec3_add_rotated_offset(float *rot, float *pos, float *ofs);
void mtx_scale_xyz(P8Mtx *, float);
void effect_color_flash_start(ColorTrack *, int);
void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
void effect_zoom_blur_start(ScreenProjection *, int);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void magus_summon_prepare_sky_backdrop(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[11];

    particle_mgr_start(&g_particle_mgr, particle, 0xB, 0, 0, 0, 0.01f);
    copy_vec(particle->translation, work->origin);
    particle->translation[1] -= 5000.0f;
    particle->rotation[1] = work->heading;
}

void magus_summon_show_sky_backdrop(void)
{
    MagusWork *work = g_scene_work;

    work->particles.objects[12].on_tick = 0;
    copy_vec(work->particles.poses[11].translation, work->origin);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[10];
    int color[4];

    particle_mgr_free(&g_particle_mgr, &work->particles.poses[11]);
    particle_mgr_start(&g_particle_mgr, particle, 0xA, 0, 0, 0, 0.01f);
    copy_vec(particle->translation, work->origin);
    particle->translation[1] -= 100.0f;
    particle->rotation[1] = work->heading;
    effect_get_saved_back_color(color);
    magus_summon_set_back_color(color[0], color[1], color[2]);
    effect_screen_fade_gray_start(&work->fades[1], 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle = &work->particles.poses[9];
    float ang;

    particle_mgr_free(&g_particle_mgr, &work->particles.poses[10]);
    particle_mgr_start(&g_particle_mgr, particle, 9, 0, 0, 0, 0.008f);
    copy_vec(particle->translation, work->origin);
    ang = work->heading + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    particle->rotation[1] = ang;
    particle->offset[2] = -5.0f;
    particle->translation[1] -= 0.5f;
}

void magus_summon_start_sister_pillars(void)
{
    float rot[4];
    float offset[4];
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;
    float ang;

    rot[0] = 0.0f;
    rot[1] = work->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    particle = &work->particles.poses[8];
    particle_mgr_start(&g_particle_mgr, particle, 8, 0, 0, 0, 0.013f);
    copy_vec(particle->translation, work->origin);
    offset[0] = -16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, particle->translation, offset);
    copy_vec(work->poses[0].position, particle->translation);
    ang = work->heading - 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    particle->rotation[1] = ang;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[7];
    particle_mgr_start(&g_particle_mgr, particle, 7, 0, 0, 0, 0.013f);
    copy_vec(particle->translation, work->origin);
    offset[0] = 0.0f;
    offset[2] = 15.5f;
    vec3_add_rotated_offset(rot, particle->translation, offset);
    copy_vec(work->poses[1].position, particle->translation);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[6];
    particle_mgr_start(&g_particle_mgr, particle, 6, 0, 0, 0, 0.013f);
    copy_vec(particle->translation, work->origin);
    offset[0] = 16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, particle->translation, offset);
    copy_vec(work->poses[2].position, particle->translation);
    ang = work->heading + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    particle->rotation[1] = ang;
    particle->translation[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(EffectScript *script)
{
    MagusWork *work = g_scene_work;
    float remaining;
    float progress;

    if (script->reg[0].number > 0) {
        script->reg[0].number--;
    }
    remaining = (float)script->reg[0].number / 20.0f;
    effect_target_make_scale_rot_mtx(3, &work->transforms[3], work->poses[3].rotation);
    progress = 1.0f - remaining;
    mtx_scale_xyz(&work->transforms[3], progress * 2.2f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(3, progress * 2.2f + remaining * 0.0001f);
    effect_target_make_scale_rot_mtx(4, &work->transforms[4], work->poses[4].rotation);
    mtx_scale_xyz(&work->transforms[4], progress * 2.0f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(4, progress * 2.0f + remaining * 0.0001f);
    effect_target_make_scale_rot_mtx(5, &work->transforms[5], work->poses[5].rotation);
    mtx_scale_xyz(&work->transforms[5], progress * 2.0f + remaining * 0.0f);
    effect_target_set_org_mtx_scale(5, progress * 2.0f + remaining * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;

    particle = &work->particles.poses[14];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0, 0, 0, 0.007f);
    copy_vec(particle->translation, work->poses[0].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[15];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0, 0, 0, 0.007f);
    copy_vec(particle->translation, work->poses[1].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[16];
    particle_mgr_start(&g_particle_mgr, particle, 4, 0, 0, 0, 0.007f);
    copy_vec(particle->translation, work->poses[2].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;
}

void magus_summon_reveal_sister_center(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_free(&g_particle_mgr, &work->particles.poses[5]);
    particle_mgr_free(&g_particle_mgr, &work->particles.poses[8]);
    particle_mgr_free(&g_particle_mgr, &work->particles.poses[7]);
    particle_mgr_free(&g_particle_mgr, &work->particles.poses[6]);

    particle = &work->particles.poses[1];
    particle_mgr_start(&g_particle_mgr, particle, 1, 6, 0, 0, 0.01f);
    copy_vec(particle->translation, work->poses[1].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 12.0f;

    flash = &work->flashes[0];
    flash->delay = 0xA;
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
    effect_color_flash_start(flash, 0xA);

    blur = &work->blurs[0];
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
    effect_zoom_blur_start(blur, 0x32);

    effect_screen_fade_gray_start(&work->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle = &work->particles.poses[2];
    particle_mgr_start(&g_particle_mgr, particle, 2, 6, 0, 0, 0.012f);
    copy_vec(particle->translation, work->poses[0].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 10.0f;

    flash = &work->flashes[0];
    flash->delay = 0xA;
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
    effect_color_flash_start(flash, 0xA);

    blur = &work->blurs[1];
    blur->rgba[3] = 0x40;
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 0x32);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle = &work->particles.poses[3];
    particle_mgr_start(&g_particle_mgr, particle, 3, 6, 0, 0, 0.008f);
    copy_vec(particle->translation, work->poses[2].position);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 6.0f;

    flash = &work->flashes[0];
    flash->delay = 0xA;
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
    effect_color_flash_start(flash, 0xA);

    blur = &work->blurs[2];
    blur->rgba[3] = 0x40;
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->mode = 4;
    blur->params[0] = 0.02f;
    blur->params[1] = 0.01f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0;
    effect_zoom_blur_start(blur, 0x32);

    effect_screen_fade_gray_start(&work->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&work->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rot[4];
    float offset[4];
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;
    ColorTrack *flash;

    particle = &work->particles.poses[0];
    particle_mgr_start(&g_particle_mgr, particle, 0, 0, 0, 0, 0.01f);
    copy_vec(particle->translation, work->origin);
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    flash = &work->flashes[1];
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

    rot[0] = 0.0f;
    rot[1] = work->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(work->poses[0].position, work->origin);
    offset[0] = -8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[0].position, offset);

    copy_vec(work->poses[1].position, work->origin);
    offset[0] = 0.0f;
    offset[2] = 13.0f;
    vec3_add_rotated_offset(rot, work->poses[1].position, offset);

    copy_vec(work->poses[2].position, work->origin);
    offset[0] = 8.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rot, work->poses[2].position, offset);
}

void magus_summon_start_glide_in(void)
{
    float *dst;
    float (*glideTo)[4];
    float rot[4];
    float offset[4];
    MagusWork *work = g_scene_work;
    ParticlePoseView *particle;

    rot[0] = 0.0f;
    rot[1] = work->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 1.0f;

    copy_vec(&work->glideFrom[0], work->poses[0].position);
    copy_vec(&work->glideTo[0], work->origin);
    offset[0] = -16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[0].x, offset);

    copy_vec(&work->glideFrom[1], work->poses[1].position);
    copy_vec(&work->glideTo[1], work->origin);
    offset[0] = 0.0f;
    offset[2] = -25.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[1].x, offset);

    dst = &work->glideFrom[2].x;
    copy_vec(dst, work->poses[2].position);
    copy_vec(&work->glideTo[2], work->origin);
    offset[0] = 16.5f;
    offset[2] = -20.0f;
    vec3_add_rotated_offset(rot, &work->glideTo[2].x, offset);

    work->glideFrames[0] = 0x43;
    work->glideFrames[1] = 0x1C;
    work->glideFrames[2] = 0x23;

    particle = &work->particles.poses[17];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0x13, 0, 0, 0.015f);
    {
        glideTo = work->glideTo;
        dst = particle->translation;
        copy_vec(dst, glideTo[0]);
    }
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;

    particle = &work->particles.poses[18];
    particle_mgr_start(&g_particle_mgr, particle, 0xD, 0x1B, 0, 0, 0.015f);
    {
        dst = particle->translation;
        copy_vec(dst, glideTo[1]);
    }
    particle->rotation[1] = work->heading;
    particle->translation[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    MagusVec pos[3];
    MagusWork *work = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float remaining, progress;

        if (work->glideFrames[i] > 0) {
            work->glideFrames[i]--;
        }
        remaining = (float)work->glideFrames[i] / g_glide_in_frames[i];
        progress = 1.0f - remaining;
        pos[i].x = work->glideTo[i].x * progress + work->glideFrom[i].x * remaining;
        pos[i].y = work->glideTo[i].y;
        pos[i].z = work->glideTo[i].z * progress + work->glideFrom[i].z * remaining;
        pos[i].w = 1.0f;
    }

    copy_vec(work->poses[0].position, &pos[0]);
    copy_vec(work->poses[1].position, &pos[1]);
    copy_vec(work->poses[2].position, &pos[2]);
}
