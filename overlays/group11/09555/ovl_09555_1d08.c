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

void magus_summon_clear_zbuf_cb(MagusParticle *o);
void magus_summon_set_back_color(s32 r, s32 g, s32 b);
void magus_summon_get_staff_tip_pos(float *pos);
void magus_summon_follow_staff_tip_cb(MagusParticle *o);
void magus_summon_staff_trail_task(P8Task *task);

#define MAGUS_SISTERS 1
#include "magus_sister_models.inc.c"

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

#include "magus_white_flash.inc.c"

#include "magus_backdrop.inc.c"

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
