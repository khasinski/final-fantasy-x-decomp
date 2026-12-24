#include "scene.h"
#include "effect_script.h"
#include "vu0.h"

extern float g_glide_in_frames[];
extern P8PppMgr g_particle_mgr;
extern MagusWork *g_scene_work;

void magus_summon_set_back_color(int a0, int a1, int a2);
void effect_target_set_org_mtx_scale(int a0, float a1);
void effect_target_make_scale_rot_mtx(int, P8Mtx *, float *);
void effect_get_saved_back_color(int *a0);
void particle_mgr_start(P8PppMgr *, void *, int, int, int, int, float);
void particle_mgr_free(P8PppMgr *, void *);
void vec3_add_rotated_offset(float *a0, float *a1, float *a2);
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
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[11];

    particle_mgr_start(&g_particle_mgr, s, 0xB, 0, 0, 0, 0.01f);
    copy_vec(s->translation, w->origin);
    s->translation[1] -= 5000.0f;
    s->rotation[1] = w->heading;
}

void magus_summon_show_sky_backdrop(void)
{
    MagusWork *w = g_scene_work;

    w->particles.objects[12].on_tick = 0;
    copy_vec(w->particles.poses[11].translation, w->origin);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[10];
    int col[4];

    particle_mgr_free(&g_particle_mgr, &w->particles.poses[11]);
    particle_mgr_start(&g_particle_mgr, s, 0xA, 0, 0, 0, 0.01f);
    copy_vec(s->translation, w->origin);
    s->translation[1] -= 100.0f;
    s->rotation[1] = w->heading;
    effect_get_saved_back_color(col);
    magus_summon_set_back_color(col[0], col[1], col[2]);
    effect_screen_fade_gray_start(&w->fades[1], 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s = &w->particles.poses[9];
    float ang;

    particle_mgr_free(&g_particle_mgr, &w->particles.poses[10]);
    particle_mgr_start(&g_particle_mgr, s, 9, 0, 0, 0, 0.008f);
    copy_vec(s->translation, w->origin);
    ang = w->heading + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->rotation[1] = ang;
    s->offset[2] = -5.0f;
    s->translation[1] -= 0.5f;
}

void magus_summon_start_sister_pillars(void)
{
    float rot[4];
    float ofs[4];
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;
    float ang;

    rot[0] = 0.0f;
    rot[1] = w->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    s = &w->particles.poses[8];
    particle_mgr_start(&g_particle_mgr, s, 8, 0, 0, 0, 0.013f);
    copy_vec(s->translation, w->origin);
    ofs[0] = -16.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, s->translation, ofs);
    copy_vec(w->poses[0].position, s->translation);
    ang = w->heading - 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->rotation[1] = ang;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[7];
    particle_mgr_start(&g_particle_mgr, s, 7, 0, 0, 0, 0.013f);
    copy_vec(s->translation, w->origin);
    ofs[0] = 0.0f;
    ofs[2] = 15.5f;
    vec3_add_rotated_offset(rot, s->translation, ofs);
    copy_vec(w->poses[1].position, s->translation);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[6];
    particle_mgr_start(&g_particle_mgr, s, 6, 0, 0, 0, 0.013f);
    copy_vec(s->translation, w->origin);
    ofs[0] = 16.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, s->translation, ofs);
    copy_vec(w->poses[2].position, s->translation);
    ang = w->heading + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->rotation[1] = ang;
    s->translation[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(EffectScript *script)
{
    MagusWork *w = g_scene_work;
    float t;
    float u;

    if (script->reg[0].number > 0) {
        script->reg[0].number--;
    }
    t = (float)script->reg[0].number / 20.0f;
    effect_target_make_scale_rot_mtx(3, &w->transforms[3], w->poses[3].rotation);
    u = 1.0f - t;
    mtx_scale_xyz(&w->transforms[3], u * 2.2f + t * 0.0f);
    effect_target_set_org_mtx_scale(3, u * 2.2f + t * 0.0001f);
    effect_target_make_scale_rot_mtx(4, &w->transforms[4], w->poses[4].rotation);
    mtx_scale_xyz(&w->transforms[4], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(4, u * 2.0f + t * 0.0001f);
    effect_target_make_scale_rot_mtx(5, &w->transforms[5], w->poses[5].rotation);
    mtx_scale_xyz(&w->transforms[5], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(5, u * 2.0f + t * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;

    s = &w->particles.poses[14];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->translation, w->poses[0].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[15];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->translation, w->poses[1].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[16];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->translation, w->poses[2].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;
}

void magus_summon_reveal_sister_center(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;
    ColorTrack *flash;
    ScreenProjection *blur;

    particle_mgr_free(&g_particle_mgr, &w->particles.poses[5]);
    particle_mgr_free(&g_particle_mgr, &w->particles.poses[8]);
    particle_mgr_free(&g_particle_mgr, &w->particles.poses[7]);
    particle_mgr_free(&g_particle_mgr, &w->particles.poses[6]);

    s = &w->particles.poses[1];
    particle_mgr_start(&g_particle_mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->translation, w->poses[1].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 12.0f;

    flash = &w->flashes[0];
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
    effect_zoom_blur_start(blur, 0x32);

    effect_screen_fade_gray_start(&w->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;
    ColorTrack *flash;
    ScreenProjection *blur;

    s = &w->particles.poses[2];
    particle_mgr_start(&g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->translation, w->poses[0].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 10.0f;

    flash = &w->flashes[0];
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

    blur = &w->blurs[1];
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

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;
    ColorTrack *flash;
    ScreenProjection *blur;

    s = &w->particles.poses[3];
    particle_mgr_start(&g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->translation, w->poses[2].position);
    s->rotation[1] = w->heading;
    s->translation[1] -= 6.0f;

    flash = &w->flashes[0];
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

    blur = &w->blurs[2];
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

    effect_screen_fade_gray_start(&w->fades[0], 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(&w->fades[1], 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rot[4];
    float ofs[4];
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;
    ColorTrack *flash;

    s = &w->particles.poses[0];
    particle_mgr_start(&g_particle_mgr, s, 0, 0, 0, 0, 0.01f);
    copy_vec(s->translation, w->origin);
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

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

    rot[0] = 0.0f;
    rot[1] = w->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    copy_vec(w->poses[0].position, w->origin);
    ofs[0] = -8.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, w->poses[0].position, ofs);

    copy_vec(w->poses[1].position, w->origin);
    ofs[0] = 0.0f;
    ofs[2] = 13.0f;
    vec3_add_rotated_offset(rot, w->poses[1].position, ofs);

    copy_vec(w->poses[2].position, w->origin);
    ofs[0] = 8.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, w->poses[2].position, ofs);
}

void magus_summon_start_glide_in(void)
{
    float *d;
    float (*glideTo)[4];
    float rot[4];
    float ofs[4];
    MagusWork *w = g_scene_work;
    ParticlePoseView *s;

    rot[0] = 0.0f;
    rot[1] = w->heading;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    copy_vec(&w->glideFrom[0], w->poses[0].position);
    copy_vec(&w->glideTo[0], w->origin);
    ofs[0] = -16.5f;
    ofs[2] = -20.0f;
    vec3_add_rotated_offset(rot, &w->glideTo[0].x, ofs);

    copy_vec(&w->glideFrom[1], w->poses[1].position);
    copy_vec(&w->glideTo[1], w->origin);
    ofs[0] = 0.0f;
    ofs[2] = -25.0f;
    vec3_add_rotated_offset(rot, &w->glideTo[1].x, ofs);

    d = &w->glideFrom[2].x;
    copy_vec(d, w->poses[2].position);
    copy_vec(&w->glideTo[2], w->origin);
    ofs[0] = 16.5f;
    ofs[2] = -20.0f;
    vec3_add_rotated_offset(rot, &w->glideTo[2].x, ofs);

    w->glideFrames[0] = 0x43;
    w->glideFrames[1] = 0x1C;
    w->glideFrames[2] = 0x23;

    s = &w->particles.poses[17];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    {
        glideTo = w->glideTo;
        d = s->translation;
        copy_vec(d, glideTo[0]);
    }
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;

    s = &w->particles.poses[18];
    particle_mgr_start(&g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    {
        d = s->translation;
        copy_vec(d, glideTo[1]);
    }
    s->rotation[1] = w->heading;
    s->translation[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    MagusVec v[3];
    MagusWork *w = g_scene_work;
    int i;

    for (i = 0; i < 3; i++) {
        float t, u;

        if (w->glideFrames[i] > 0) {
            w->glideFrames[i]--;
        }
        t = (float)w->glideFrames[i] / g_glide_in_frames[i];
        u = 1.0f - t;
        v[i].x = w->glideTo[i].x * u + w->glideFrom[i].x * t;
        v[i].y = w->glideTo[i].y;
        v[i].z = w->glideTo[i].z * u + w->glideFrom[i].z * t;
        v[i].w = 1.0f;
    }

    copy_vec(w->poses[0].position, &v[0]);
    copy_vec(w->poses[1].position, &v[1]);
    copy_vec(w->poses[2].position, &v[2]);
}
