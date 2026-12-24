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

#define MAGUS_SISTERS 0
#define MAGUS_GLIDE_FRAMES g_glide_in_frames
#include "magus_sisters.inc.c"
