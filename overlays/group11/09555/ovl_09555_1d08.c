#include "animated_particle_slot.h"
#include "effect_script.h"
#include "p8_math.h"

#include "ovl_resident.h"
#include "externs.h"
#include "scene.h"

extern void *effect_target_get_handle(s32);
extern void *effect_target_get_weapon_handle(s32, s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_chr_load_start(s32);
extern struct Chr *effect_chr_alloc_with_mgrp(s32);
extern void effect_chr_dispose_with_mgrp(s32);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_get_saved_back_color(s32 *);
extern void effect_set_map_render(s32);
extern void effect_task_free(P8Task *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void mtx_scale_xyz(void *, float);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void animated_trail_draw(AnimatedTrail *, void *, void *);
extern void effect_camera_free(void);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

/* The models of the three sisters: their place in the target list, their battle character and their model file. */
enum {
    MAGUS_LEFT_TARGET = 3, MAGUS_CENTER_TARGET, MAGUS_RIGHT_TARGET,
    MAGUS_LEFT_CHR = 0x20, MAGUS_CENTER_CHR, MAGUS_RIGHT_CHR,
    MAGUS_LEFT_MODEL = 0x301A, MAGUS_CENTER_MODEL, MAGUS_RIGHT_MODEL
};

void magus_summon_clear_zbuf_cb(MagusParticle *o);
void magus_summon_set_back_color(s32 r, s32 g, s32 b);
void magus_summon_get_staff_tip_pos(float *pos);
void magus_summon_follow_staff_tip_cb(MagusParticle *o);
void magus_summon_staff_trail_task(P8Task *task);

void magus_summon_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(MAGUS_LEFT_TARGET));
    Ch_Dispose(effect_target_get_handle(MAGUS_CENTER_TARGET));
    Ch_Dispose(effect_target_get_handle(MAGUS_RIGHT_TARGET));
    effect_chr_dispose_with_mgrp(MAGUS_LEFT_MODEL);
    effect_chr_dispose_with_mgrp(MAGUS_CENTER_MODEL);
    effect_chr_dispose_with_mgrp(MAGUS_RIGHT_MODEL);
    effect_set_map_render(1);
    effect_camera_free();
}

void magus_summon_load_sisters(void)
{
    effect_chr_load_start(MAGUS_LEFT_MODEL);
    effect_chr_load_start(MAGUS_CENTER_MODEL);
    effect_chr_load_start(MAGUS_RIGHT_MODEL);
}

void magus_summon_spawn_sisters_hidden(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusTargets *targets = &g_targets;
    struct Chr *sister;

    sister = effect_chr_alloc_with_mgrp(MAGUS_LEFT_MODEL);
    targets->handles[MAGUS_LEFT_CHR] = (sptr)sister;
    targets->ids[MAGUS_LEFT_TARGET] = MAGUS_LEFT_CHR;
    Ch_EnClip(sister, 0);

    sister = effect_chr_alloc_with_mgrp(MAGUS_CENTER_MODEL);
    targets->handles[MAGUS_CENTER_CHR] = (sptr)sister;
    targets->ids[MAGUS_CENTER_TARGET] = MAGUS_CENTER_CHR;
    Ch_EnClip(sister, 0);

    sister = effect_chr_alloc_with_mgrp(MAGUS_RIGHT_MODEL);
    targets->handles[MAGUS_RIGHT_CHR] = (sptr)sister;
    targets->ids[MAGUS_RIGHT_TARGET] = MAGUS_RIGHT_CHR;
    Ch_EnClip(sister, 0);

    targets->count += 3;

    effect_target_set_org_mtx(MAGUS_LEFT_TARGET, &w->chrMatrices[4]);
    copy_vec(&w->poses[4].rotation, &w->poses[1].rotation);
    copy_vec(&w->poses[4].position, &w->poses[1].position);
    w->poses[4].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_LEFT_TARGET, &w->chrMatrices[4], &w->poses[4].rotation);
    mtx_scale_xyz(&w->chrMatrices[4], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_LEFT_TARGET, 0.0001f);

    effect_target_set_org_mtx(MAGUS_CENTER_TARGET, &w->chrMatrices[5]);
    copy_vec(&w->poses[5].rotation, &w->poses[2].rotation);
    copy_vec(&w->poses[5].position, &w->poses[2].position);
    w->poses[5].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_CENTER_TARGET, &w->chrMatrices[5], &w->poses[5].rotation);
    mtx_scale_xyz(&w->chrMatrices[5], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_CENTER_TARGET, 0.0001f);

    effect_target_set_org_mtx(MAGUS_RIGHT_TARGET, &w->chrMatrices[6]);
    copy_vec(&w->poses[6].rotation, &w->poses[3].rotation);
    copy_vec(&w->poses[6].position, &w->poses[3].position);
    w->poses[6].position.f[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(MAGUS_RIGHT_TARGET, &w->chrMatrices[6], &w->poses[6].rotation);
    mtx_scale_xyz(&w->chrMatrices[6], 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_RIGHT_TARGET, 0.0001f);
}

void magus_summon_brighten_screen(void)
{
    effect_screen_fade_gray_start(&g_scene_work->fades[0], 0x1E, 0, 1.0f, 1.2f);
}

void magus_summon_clear_zbuf_cb(MagusParticle *o)
{
    op_zbuf_fill(0);
}

void magus_summon_start_dome_particle(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[12];

    particle_mgr_start(&g_particle_mgr, s, 0xC, 0, 0, 0, 0.0055f);
    copy_vec(s->trans, &w->origin);
    s->on_tick = magus_summon_clear_zbuf_cb;
    w->domeFrames = 40;
    s->rot[1] = w->yaw;
    s->trans[1] -= 10.0f;
}

void magus_summon_grow_dome_particle(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s;
    float t;
    float sc;

    if (w->domeFrames > 0) {
        w->domeFrames--;
    }
    t = (float)w->domeFrames / 40.0f;
    sc = (1.0f - t) * 0.0165f + t * 0.0055f;
    s = &w->particles[12];
    s->scale[3] = sc;
    s->scale[2] = sc;
    s->scale[1] = sc;
    s->scale[0] = sc;
}

void magus_summon_flash_white_long(void)
{
    MagusSummonWork *w = g_scene_work;
    ColorTrack *flash = &w->flashes[0];

    flash->end[2] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[3] = 0x80;
    flash->blend = 0x48;
    flash->start[3] = 0;
    flash->start[2] = 0;
    flash->start[1] = 0;
    flash->start[0] = 0;
    flash->delay = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    flash->hold = 1;

    flash = &w->flashes[1];
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    flash->delay = 0x15;
    effect_color_flash_start(flash, 0x3C);
}

void magus_summon_flash_white_short(void)
{
    MagusSummonWork *w = g_scene_work;
    ColorTrack *flash = &w->flashes[0];

    flash->end[2] = 0xFF;
    flash->end[1] = 0xFF;
    flash->end[0] = 0xFF;
    flash->end[3] = 0x80;
    flash->blend = 0x48;
    flash->start[3] = 0;
    flash->start[2] = 0;
    flash->start[1] = 0;
    flash->start[0] = 0;
    flash->delay = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    flash->hold = 1;

    flash = &w->flashes[1];
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->blend = 0x48;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->fix = 0;
    flash->delay = 0x15;
    effect_color_flash_start(flash, 0x1E);
}

void magus_summon_set_back_color(s32 r, s32 g, s32 b)
{
    s32 col[4];
    col[0] = r;
    col[1] = g;
    col[2] = b;
    col[3] = 0x80;
    yiSetBackColor(col);
}

void magus_summon_prepare_sky_backdrop(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[11];

    particle_mgr_start(&g_particle_mgr, s, 0xB, 0, 0, 0, 0.01f);
    copy_vec(s->trans, &w->origin);
    s->trans[1] -= 5000.0f;
    s->rot[1] = w->yaw;
}

void magus_summon_show_sky_backdrop(void)
{
    MagusSummonWork *w = g_scene_work;

    w->particles[12].on_tick = 0;
    copy_vec(w->particles[11].trans, &w->origin);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    s32 col[4];
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[10];

    particle_mgr_free(&g_particle_mgr, &w->particles[11]);
    particle_mgr_start(&g_particle_mgr, s, 0xA, 0, 0, 0, 0.01f);
    copy_vec(s->trans, &w->origin);
    s->trans[1] -= 100.0f;
    s->rot[1] = w->yaw;
    effect_get_saved_back_color(col);
    magus_summon_set_back_color(col[0], col[1], col[2]);
    effect_screen_fade_gray_start(&w->fades[1], 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[9];

    particle_mgr_free(&g_particle_mgr, &w->particles[10]);
    particle_mgr_start(&g_particle_mgr, s, 9, 0, 0, 0, 0.008f);
    copy_vec(s->trans, &w->origin);
    s->rot[1] = wrapped_angle(w->yaw + 3.1415927f);
    s->offset[2] = -5.0f;
    s->trans[1] -= 0.5f;
}

void magus_summon_start_sister_pillars(void)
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

    s = &w->particles[8];
    particle_mgr_start(&g_particle_mgr, s, 8, 0, 0, 0, 0.013f);
    copy_vec(s->trans, &w->origin);
    offset[0] = -16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rotation, s->trans, offset);
    copy_vec(&w->poses[1].position, s->trans);
    s->rot[1] = wrapped_angle(w->yaw - 0.7853982f);
    s->trans[1] -= 0.5f;

    s = &w->particles[7];
    particle_mgr_start(&g_particle_mgr, s, 7, 0, 0, 0, 0.013f);
    copy_vec(s->trans, &w->origin);
    offset[0] = 0.0f;
    offset[2] = 15.5f;
    vec3_add_rotated_offset(rotation, s->trans, offset);
    copy_vec(&w->poses[2].position, s->trans);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;

    s = &w->particles[6];
    particle_mgr_start(&g_particle_mgr, s, 6, 0, 0, 0, 0.013f);
    copy_vec(s->trans, &w->origin);
    offset[0] = 16.5f;
    offset[2] = -0.8f;
    vec3_add_rotated_offset(rotation, s->trans, offset);
    copy_vec(&w->poses[3].position, s->trans);
    s->rot[1] = wrapped_angle(w->yaw + 0.7853982f);
    s->trans[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(EffectScript *script)
{
    MagusSummonWork *w = g_scene_work;
    float t;
    float u;

    if (script->reg[0].number > 0) {
        script->reg[0].number--;
    }
    t = (float)script->reg[0].number / 20.0f;
    effect_target_make_scale_rot_mtx(MAGUS_LEFT_TARGET, &w->chrMatrices[4], &w->poses[4].rotation);
    u = 1.0f - t;
    mtx_scale_xyz(&w->chrMatrices[4], u * 2.2f + t * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_LEFT_TARGET, u * 2.2f + t * 0.0001f);

    effect_target_make_scale_rot_mtx(MAGUS_CENTER_TARGET, &w->chrMatrices[5], &w->poses[5].rotation);
    mtx_scale_xyz(&w->chrMatrices[5], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_CENTER_TARGET, u * 2.0f + t * 0.0001f);

    effect_target_make_scale_rot_mtx(MAGUS_RIGHT_TARGET, &w->chrMatrices[6], &w->poses[6].rotation);
    mtx_scale_xyz(&w->chrMatrices[6], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(MAGUS_RIGHT_TARGET, u * 2.0f + t * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s;

    s = &w->particles[14];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->trans, &w->poses[1].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;

    s = &w->particles[15];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->trans, &w->poses[2].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;

    s = &w->particles[16];
    particle_mgr_start(&g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->trans, &w->poses[3].position);
    s->rot[1] = w->yaw;
    s->trans[1] -= 0.5f;
}

void magus_summon_get_staff_tip_pos(float *pos)
{
    Ch_OptposGet(effect_target_get_weapon_handle(0, 0), 0xE, pos);
}

void magus_summon_follow_staff_tip_cb(MagusParticle *o)
{
    magus_summon_get_staff_tip_pos(o->trans);
}

void magus_summon_start_staff_glow(void)
{
    MagusSummonWork *w = g_scene_work;
    MagusParticle *s = &w->particles[5];

    particle_mgr_start(&g_particle_mgr, s, 5, 0, 0, 0, 0.007f);
    s->rot[1] = w->yaw;
    s->on_tick = magus_summon_follow_staff_tip_cb;
}

void magus_summon_staff_trail_task(P8Task *task)
{
    float mat[4][4];
    float pos[4];
    MagusSummonWork *w = g_scene_work;
    AnimatedParticleSlot *spark;
    s32 i;

    if (w->trailFrames > 0) {
        w->trailFrames--;
    }
    if (w->trailFrames <= 0) {
        if (w->staffTrail.steps <= 8) {
            effect_task_free(task);
            return;
        }
        w->staffTrail.steps -= 8;
    }

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.04f;
    mat[1][1] = 0.04f;
    mat[0][0] = 0.04f;
    magus_summon_get_staff_tip_pos(pos);
    animated_trail_draw(&w->staffTrail, mat, pos);
    if (w->sparkFrames > 0) {
        w->sparkFrames--;
        for (i = 0; i < 2; i++) {
            spark = animated_particle_pool_alloc();
            if (spark == 0) {
                return;
            }
            shape_player_init(&spark->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 2));
            copy_vec(spark->pos, pos);
            spark->pos[0] += op_random(1.0f);
            spark->pos[1] += op_random(1.0f);
            spark->pos[2] += op_random(1.0f);
            spark->velocity[0] = op_random(0.1f);
            spark->velocity[1] = op_random(0.05f) + 0.2f;
            spark->velocity[2] = op_random(0.1f);
            spark->angle = 0.0f;
            spark->acceleration[0] = -spark->velocity[0] * 0.01f;
            spark->acceleration[1] = spark->velocity[1] * 0.01f;
            spark->acceleration[2] = -spark->velocity[2] * 0.01f;
            spark->accelerationScale = 1.0f;
            spark->baseScale = (op_random(0.2f) + 1.0f) * 0.015f;
            spark->colorDuration = 0;
            spark->life = 0x11;
        }
        if (w->sparkFrames >= 9) {
            for (i = 0; i < 2; i++) {
                spark = animated_particle_pool_alloc();
                if (spark == 0) {
                    return;
                }
                shape_player_init(&spark->animation, op_oef2_a_get(g_effect_oef2_data, 9, 0));
                copy_vec(spark->pos, pos);
                spark->pos[0] += op_random(1.0f);
                spark->pos[1] += op_random(1.0f);
                spark->pos[2] += op_random(1.0f);
                spark->velocity[0] = op_random(0.1f);
                spark->velocity[1] = op_random(0.05f) + 0.2f;
                spark->velocity[2] = op_random(0.1f);
                spark->angle = 0.0f;
                spark->acceleration[0] = -spark->velocity[0] * 0.01f;
                spark->acceleration[1] = spark->velocity[1] * 0.01f;
                spark->acceleration[2] = -spark->velocity[2] * 0.01f;
                spark->accelerationScale = 1.0f;
                spark->baseScale = (op_random(0.2f) + 1.0f) * 0.015f;
                spark->colorDuration = 0;
                spark->life = 0x1C;
            }
        }
    }
}
