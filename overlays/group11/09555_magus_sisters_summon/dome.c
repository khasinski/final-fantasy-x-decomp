#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/script/effect_script.h"
#include "shared/math/effect_interpolation.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"
#include "shared/magus_summon_scene_work.h"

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

void magus_summon_clear_zbuf_cb(MagusParticle *particle);
void magus_summon_set_back_color(s32 r, s32 g, s32 b);
void magus_summon_get_staff_tip_pos(float *pos);
void magus_summon_follow_staff_tip_cb(MagusParticle *particle);
void magus_summon_staff_trail_task(P8Task *task);

#define MAGUS_SISTERS 1
#include "shared/magus_sister_models.inc.c"

void magus_summon_brighten_screen(void)
{
    effect_screen_fade_gray_start(&g_scene_work->fades[0], 0x1E, 0, 1.0f, 1.2f);
}

void magus_summon_clear_zbuf_cb(MagusParticle *particle)
{
    op_zbuf_fill(0);
}

void magus_summon_start_dome_particle(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[12];

    particle_mgr_start(&g_particle_mgr, particle, 0xC, 0.0055f, 0, 0, 0);
    copy_vec(particle->trans, &work->origin);
    particle->on_tick = magus_summon_clear_zbuf_cb;
    work->domeFrames = 40;
    particle->rot[1] = work->yaw;
    particle->trans[1] -= 10.0f;
}

void magus_summon_grow_dome_particle(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle;
    float start; /* the part of the first size, 1 to 0 */
    float scale;

    if (work->domeFrames > 0) {
        work->domeFrames--;
    }
    start = (float)work->domeFrames / 40.0f;
    scale = (1.0f - start) * 0.0165f + start * 0.0055f;
    particle = &work->particles[12];
    particle->scale[3] = scale;
    particle->scale[2] = scale;
    particle->scale[1] = scale;
    particle->scale[0] = scale;
}

void magus_summon_flash_white_long(void)
{
    MagusSummonWork *work = g_scene_work;
    ColorTrack *flash = &work->flashes[0];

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

    flash = &work->flashes[1];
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

#include "shared/magus_white_flash.inc.c"

#include "shared/magus_backdrop.inc.c"

void magus_summon_get_staff_tip_pos(float *pos)
{
    Ch_OptposGet(effect_target_get_weapon_handle(0, 0), 0xE, pos);
}

void magus_summon_follow_staff_tip_cb(MagusParticle *particle)
{
    magus_summon_get_staff_tip_pos(particle->trans);
}

void magus_summon_start_staff_glow(void)
{
    MagusSummonWork *work = g_scene_work;
    MagusParticle *particle = &work->particles[5];

    particle_mgr_start(&g_particle_mgr, particle, 5, 0.007f, 0, 0, 0);
    particle->rot[1] = work->yaw;
    particle->on_tick = magus_summon_follow_staff_tip_cb;
}

void magus_summon_staff_trail_task(P8Task *task)
{
    float matrix[4][4];
    float pos[4];
    MagusSummonWork *work = g_scene_work;
    AnimatedParticleSlot *spark;
    s32 i;

    if (work->trailFrames > 0) {
        work->trailFrames--;
    }
    if (work->trailFrames <= 0) {
        if (work->staffTrail.steps <= 8) {
            effect_task_free(task);
            return;
        }
        work->staffTrail.steps -= 8;
    }

    sceVu0UnitMatrix(matrix);
    matrix[2][2] = 0.04f;
    matrix[1][1] = 0.04f;
    matrix[0][0] = 0.04f;
    magus_summon_get_staff_tip_pos(pos);
    animated_trail_draw(&work->staffTrail, matrix, pos);
    if (work->sparkFrames > 0) {
        work->sparkFrames--;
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
        if (work->sparkFrames >= 9) {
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
