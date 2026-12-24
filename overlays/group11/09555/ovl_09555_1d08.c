#include "color_track.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xF];
    u8 b17;
    u8 b18;
    u8 b19;
    u8 pad1A[0xAA];
    void *pC4;
    void *pC8;
    void *pCC;
} Obj1258;

typedef struct {
    u8 pad00[0x60];
    float scale[4];       /* 0x60..0x70 */
    u8 pad70[0x54];
    float fC4;            /* 0xC4 */
    u8 padC8[0x8];
    float pos[4];         /* 0xD0..0xE0 */
    u8 padE0[0x8];
    float fE8;            /* 0xE8 */
    u8 padEC[0x18];
    void *cb104;          /* 0x104 */
    u8 pad108[0x28];      /* total 0x130 */
} Sub130_09555_1d08;

typedef struct {
    u8 pad00[0x210];
    u8 b210;
    u8 b211;
    u8 b212;
    u8 b213;
    u8 pad214[0x8];
    float f21C;
    float f220;
    u8 pad224[0x4];
    s32 w228;
    u8 pad22C[0x4];
} TrailObj;

typedef struct {
    u8 pad00[0x2C];
    s32 timer;
} TimerTask;

typedef struct {
    Sub130_09555_1d08 sub[13];       /* 0x000..0xF70 (13 * 0x130 = 0xF70) */
    u8 padF70[0x130];     /* 0xF70..0x10A0 */
    Sub130_09555_1d08 sub10A0[3];    /* 0x10A0, 0x11D0, 0x1300 */
    u8 pad1430[0x490];    /* 0x1430..0x18C0 */
    u8 m18C0[0x40];
    u8 m1900[0x40];
    u8 m1940[0x40];
    u8 pad1980[0x20];
    float v19A0[4];
    float v19B0[4];
    float v19C0[4];
    float v19D0[4];
    float v19E0[4];
    float v19F0[4];
    float v1A00[4];
    float v1A10[4];
    float v1A20[4];
    float v1A30[4];
    float v1A40[4];
    float v1A50[4];
    float v1A60[4];
    u8 pad1A70[0x60];
    ColorTrack objA[2];         /* 0x1AD0, 0x1B70 */
    u8 b1C10[0x40];
    u8 b1C50[0xB0];
    u8 pad1D00[0x3C0];
    TrailObj trail;       /* 0x20C0..0x22EC? wait 0x20C0 + 0x228 = 0x22E8! */
    float f22F0;          /* 0x22F0 */
    s32 w22F4;            /* 0x22F4 */
    s32 w22F8;            /* 0x22F8 */
    s32 w22FC;            /* 0x22FC */
} Work9555_09555_1d08;

extern Obj1258 g_targets;
extern Work9555_09555_1d08 *g_scene_work;


extern void *effect_target_get_handle(s32);
extern void *effect_target_get_weapon_handle(s32, s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_chr_load_start(s32);
extern void *effect_chr_alloc_with_mgrp(s32);
extern void effect_chr_dispose_with_mgrp(s32);
extern void effect_target_set_org_mtx_scale(s32, float);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_get_saved_back_color(s32 *);
extern void effect_set_map_render(s32);
extern void effect_task_free(void);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void mtx_scale_xyz(void *, float);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void animated_trail_draw(void *, void *, void *);
extern void effect_camera_free(void);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void magus_summon_clear_zbuf_cb(void);
void magus_summon_set_back_color(s32 a0, s32 a1, s32 a2);
void magus_summon_get_staff_tip_pos(float *a0);
void magus_summon_follow_staff_tip_cb(Sub130_09555_1d08 *a0);
void magus_summon_staff_trail_task(void);

void magus_summon_cleanup(void)
{
    Ch_Dispose(effect_target_get_handle(3));
    Ch_Dispose(effect_target_get_handle(4));
    Ch_Dispose(effect_target_get_handle(5));
    effect_chr_dispose_with_mgrp(0x301A);
    effect_chr_dispose_with_mgrp(0x301B);
    effect_chr_dispose_with_mgrp(0x301C);
    effect_set_map_render(1);
    effect_camera_free();
}

void magus_summon_load_sisters(void)
{
    effect_chr_load_start(0x301A);
    effect_chr_load_start(0x301B);
    effect_chr_load_start(0x301C);
}

void magus_summon_spawn_sisters_hidden(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Obj1258 *d = &g_targets;
    void *p;

    p = effect_chr_alloc_with_mgrp(0x301A);
    d->pC4 = p;
    d->b17 = 0x20;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301B);
    d->pC8 = p;
    d->b18 = 0x21;
    Ch_EnClip(p, 0);

    p = effect_chr_alloc_with_mgrp(0x301C);
    d->pCC = p;
    d->b19 = 0x22;
    Ch_EnClip(p, 0);

    d->w04 += 3;

    effect_target_set_org_mtx(3, w->m18C0);
    copy_vec(w->v1A00, w->v19A0);
    {
        float *dst = w->v1A10;
        copy_vec(dst, w->v19B0);
    }
    w->v1A10[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(3, w->m18C0, w->v1A00);
    mtx_scale_xyz(w->m18C0, 0.0f);
    effect_target_set_org_mtx_scale(3, 0.0001f);

    effect_target_set_org_mtx(4, w->m1900);
    copy_vec(w->v1A20, w->v19C0);
    {
        float *dst = w->v1A30;
        copy_vec(dst, w->v19D0);
    }
    w->v1A30[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(4, w->m1900, w->v1A20);
    mtx_scale_xyz(w->m1900, 0.0f);
    effect_target_set_org_mtx_scale(4, 0.0001f);

    effect_target_set_org_mtx(5, w->m1940);
    copy_vec(w->v1A40, w->v19E0);
    {
        float *dst = w->v1A50;
        copy_vec(dst, w->v19F0);
    }
    w->v1A50[1] -= 1.0f;
    effect_target_make_scale_rot_mtx(5, w->m1940, w->v1A40);
    mtx_scale_xyz(w->m1940, 0.0f);
    effect_target_set_org_mtx_scale(5, 0.0001f);
}

void magus_summon_brighten_screen(void)
{
    effect_screen_fade_gray_start(g_scene_work->b1C10, 0x1E, 0, 1.0f, 1.2f);
}

void magus_summon_clear_zbuf_cb(void)
{
    op_zbuf_fill(0);
}

void magus_summon_start_dome_particle(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s = &w->sub[12];

    particle_mgr_start(g_particle_mgr, s, 0xC, 0, 0, 0, 0.0055f);
    copy_vec(s->pos, w->v1A60);
    s->cb104 = (void *)magus_summon_clear_zbuf_cb;
    w->w22F4 = 0x28;
    s->fC4 = w->f22F0;
    s->pos[1] -= 10.0f;
}

void magus_summon_grow_dome_particle(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s;
    float t;
    float sc;

    if (w->w22F4 > 0) {
        w->w22F4--;
    }
    t = (float)w->w22F4 / 40.0f;
    sc = (1.0f - t) * 0.0165f + t * 0.0055f;
    s = &w->sub[12];
    s->scale[3] = sc;
    s->scale[2] = sc;
    s->scale[1] = sc;
    s->scale[0] = sc;
}

void magus_summon_flash_white_long(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    ColorTrack *a = &w->objA[0];

    a->end[2] = 0xFF;
    a->end[1] = 0xFF;
    a->end[0] = 0xFF;
    a->end[3] = 0x80;
    a->blend = 0x48;
    a->start[3] = 0;
    a->start[2] = 0;
    a->start[1] = 0;
    a->start[0] = 0;
    a->delay = 0;
    a->fix = 0;
    effect_color_flash_start(a, 0x14);
    a->hold = 1;

    a = &w->objA[1];
    a->start[2] = 0xFF;
    a->start[1] = 0xFF;
    a->start[0] = 0xFF;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    a->delay = 0x15;
    effect_color_flash_start(a, 0x3C);
}

void magus_summon_flash_white_short(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    ColorTrack *a = &w->objA[0];

    a->end[2] = 0xFF;
    a->end[1] = 0xFF;
    a->end[0] = 0xFF;
    a->end[3] = 0x80;
    a->blend = 0x48;
    a->start[3] = 0;
    a->start[2] = 0;
    a->start[1] = 0;
    a->start[0] = 0;
    a->delay = 0;
    a->fix = 0;
    effect_color_flash_start(a, 0x14);
    a->hold = 1;

    a = &w->objA[1];
    a->start[2] = 0xFF;
    a->start[1] = 0xFF;
    a->start[0] = 0xFF;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    a->delay = 0x15;
    effect_color_flash_start(a, 0x1E);
}

void magus_summon_set_back_color(s32 a0, s32 a1, s32 a2)
{
    s32 col[4];
    col[0] = a0;
    col[1] = a1;
    col[2] = a2;
    col[3] = 0x80;
    yiSetBackColor(col);
}

void magus_summon_prepare_sky_backdrop(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s = &w->sub[11];

    particle_mgr_start(g_particle_mgr, s, 0xB, 0, 0, 0, 0.01f);
    copy_vec(s->pos, w->v1A60);
    s->pos[1] -= 5000.0f;
    s->fC4 = w->f22F0;
}

void magus_summon_show_sky_backdrop(void)
{
    Work9555_09555_1d08 *w = g_scene_work;

    w->sub[12].cb104 = 0;
    copy_vec(w->sub[11].pos, w->v1A60);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    s32 col[4];
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s = &w->sub[10];

    particle_mgr_free(g_particle_mgr, &w->sub[11]);
    particle_mgr_start(g_particle_mgr, s, 0xA, 0, 0, 0, 0.01f);
    copy_vec(s->pos, w->v1A60);
    s->pos[1] -= 100.0f;
    s->fC4 = w->f22F0;
    effect_get_saved_back_color(col);
    magus_summon_set_back_color(col[0], col[1], col[2]);
    effect_screen_fade_gray_start(w->b1C50, 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s = &w->sub[9];
    float ang;

    particle_mgr_free(g_particle_mgr, &w->sub[10]);
    particle_mgr_start(g_particle_mgr, s, 9, 0, 0, 0, 0.008f);
    copy_vec(s->pos, w->v1A60);
    ang = w->f22F0 + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->fC4 = ang;
    s->fE8 = -5.0f;
    s->pos[1] -= 0.5f;
}

void magus_summon_start_sister_pillars(void)
{
    float v00[4];
    float v10[4];
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s;
    float ang;

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    s = &w->sub[8];
    particle_mgr_start(g_particle_mgr, s, 8, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->v1A60);
    v10[0] = -16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, s->pos, v10);
    copy_vec(w->v19B0, s->pos);
    ang = w->f22F0 - 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->fC4 = ang;
    s->pos[1] -= 0.5f;

    s = &w->sub[7];
    particle_mgr_start(g_particle_mgr, s, 7, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->v1A60);
    v10[0] = 0.0f;
    v10[2] = 15.5f;
    vec3_add_rotated_offset(v00, s->pos, v10);
    copy_vec(w->v19D0, s->pos);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;

    s = &w->sub[6];
    particle_mgr_start(g_particle_mgr, s, 6, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->v1A60);
    v10[0] = 16.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, s->pos, v10);
    copy_vec(w->v19F0, s->pos);
    ang = w->f22F0 + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->fC4 = ang;
    s->pos[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(TimerTask *task)
{
    Work9555_09555_1d08 *w = g_scene_work;
    float t;
    float u;

    if (task->timer > 0) {
        task->timer--;
    }
    t = (float)task->timer / 20.0f;
    effect_target_make_scale_rot_mtx(3, w->m18C0, w->v1A00);
    u = 1.0f - t;
    mtx_scale_xyz(w->m18C0, u * 2.2f + t * 0.0f);
    effect_target_set_org_mtx_scale(3, u * 2.2f + t * 0.0001f);

    effect_target_make_scale_rot_mtx(4, w->m1900, w->v1A20);
    mtx_scale_xyz(w->m1900, u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(4, u * 2.0f + t * 0.0001f);

    effect_target_make_scale_rot_mtx(5, w->m1940, w->v1A40);
    mtx_scale_xyz(w->m1940, u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(5, u * 2.0f + t * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s;

    s = &w->sub10A0[0];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->v19B0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;

    s = &w->sub10A0[1];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->v19D0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;

    s = &w->sub10A0[2];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->v19F0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;
}

void magus_summon_get_staff_tip_pos(float *a0)
{
    Ch_OptposGet(effect_target_get_weapon_handle(0, 0), 0xE, a0);
}

void magus_summon_follow_staff_tip_cb(Sub130_09555_1d08 *a0)
{
    magus_summon_get_staff_tip_pos(a0->pos);
}

void magus_summon_start_staff_glow(void)
{
    Work9555_09555_1d08 *w = g_scene_work;
    Sub130_09555_1d08 *s = &w->sub[5];

    particle_mgr_start(g_particle_mgr, s, 5, 0, 0, 0, 0.007f);
    s->fC4 = w->f22F0;
    s->cb104 = (void *)magus_summon_follow_staff_tip_cb;
}

void magus_summon_staff_trail_task(void)
{
    float mat[4][4];
    float pos[4];
    Work9555_09555_1d08 *w = g_scene_work;
    AnimatedParticleSlot *sp;
    s32 i;

    if (w->w22F8 > 0) {
        w->w22F8--;
    }
    if (w->w22F8 <= 0) {
        if (w->trail.w228 <= 8) {
            effect_task_free();
            return;
        }
        w->trail.w228 -= 8;
    }

    sceVu0UnitMatrix(mat);
    mat[2][2] = 0.04f;
    mat[1][1] = 0.04f;
    mat[0][0] = 0.04f;
    magus_summon_get_staff_tip_pos(pos);
    animated_trail_draw(&w->trail, mat, pos);
    if (w->w22FC > 0) {
        w->w22FC--;
        for (i = 0; i < 2; i++) {
            sp = animated_particle_pool_alloc();
            if (sp == 0) {
                return;
            }
            shape_player_init(&sp->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 2));
            copy_vec(sp->pos, pos);
            sp->pos[0] += op_random(1.0f);
            sp->pos[1] += op_random(1.0f);
            sp->pos[2] += op_random(1.0f);
            sp->velocity[0] = op_random(0.1f);
            sp->velocity[1] = op_random(0.05f) + 0.2f;
            sp->velocity[2] = op_random(0.1f);
            sp->angle = 0.0f;
            sp->acceleration[0] = -sp->velocity[0] * 0.01f;
            sp->acceleration[1] = sp->velocity[1] * 0.01f;
            sp->acceleration[2] = -sp->velocity[2] * 0.01f;
            sp->accelerationScale = 1.0f;
            sp->baseScale = (op_random(0.2f) + 1.0f) * 0.015f;
            sp->colorDuration = 0;
            sp->life = 0x11;
        }
        if (w->w22FC >= 9) {
            for (i = 0; i < 2; i++) {
                sp = animated_particle_pool_alloc();
                if (sp == 0) {
                    return;
                }
                shape_player_init(&sp->animation, op_oef2_a_get(g_effect_oef2_data, 9, 0));
                copy_vec(sp->pos, pos);
                sp->pos[0] += op_random(1.0f);
                sp->pos[1] += op_random(1.0f);
                sp->pos[2] += op_random(1.0f);
                sp->velocity[0] = op_random(0.1f);
                sp->velocity[1] = op_random(0.05f) + 0.2f;
                sp->velocity[2] = op_random(0.1f);
                sp->angle = 0.0f;
                sp->acceleration[0] = -sp->velocity[0] * 0.01f;
                sp->acceleration[1] = sp->velocity[1] * 0.01f;
                sp->acceleration[2] = -sp->velocity[2] * 0.01f;
                sp->accelerationScale = 1.0f;
                sp->baseScale = (op_random(0.2f) + 1.0f) * 0.015f;
                sp->colorDuration = 0;
                sp->life = 0x1C;
            }
        }
    }
}
