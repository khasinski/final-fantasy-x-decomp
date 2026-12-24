#include "screen_projection.h"
#include "color_track.h"
#include "common.h"
#include "vu0.h"

typedef struct Ovl09633Sub {
    u8 pad00[0xC4];
    float fC4;          /* 0xC4 */
    u8 padC8[0x8];
    float pos[4];       /* 0xD0 */
    u8 padE0[0x8];
    float fE8;          /* 0xE8 */
    u8 padEC[0x44];
} Ovl09633Sub; /* size 0x130 */

 /* size 0xA0 */

typedef struct Ovl09633Arg {
    u8 pad00[0x2C];
    int cnt;            /* 0x2C */
} Ovl09633Arg;

typedef struct Ovl09633Work {
    Ovl09633Sub sub[12];    /* 0x000..0xE40 */
    u8 padE40[0x104];
    int wF44;               /* 0xF44 */
    u8 padF48[0x158];
    Ovl09633Sub sub2[5];    /* 0x10A0..0x1690 */
    u8 pad1690[0x1F0];
    u8 b1880[3][0x40];      /* 0x1880 */
    u8 pad1940[0x10];
    float q1950[4];         /* 0x1950 */
    u8 pad1960[0x10];
    float q1970[4];         /* 0x1970 */
    u8 pad1980[0x10];
    float q1990[4];         /* 0x1990 */
    u8 b19A0[3][0x20];      /* 0x19A0 */
    float q1A00[4];         /* 0x1A00 */
    float q1A10[3][4];      /* 0x1A10 */
    float q1A40[3][4];      /* 0x1A40 */
    ColorTrack objA[2];   /* 0x1A70, 0x1B10 */
    u8 b1BB0[0x40];         /* 0x1BB0 */
    u8 b1BF0[0x90];         /* 0x1BF0 */
    ScreenProjection objB[3];   /* 0x1C80, 0x1DC0, 0x1F00 */
    u8 pad2040[0x230];
    float f2270;            /* 0x2270 */
    u8 pad2274[0xC];
    int timer[3];           /* 0x2280 */
} Ovl09633Work;

extern float g_glide_in_frames[];
extern u8 g_particle_mgr[];
extern Ovl09633Work *g_scene_work;

void magus_summon_set_back_color(int a0, int a1, int a2);
void effect_target_set_org_mtx_scale(int a0, float a1);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void effect_get_saved_back_color(int *a0);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, int a5, float a6);
void particle_mgr_free(void *a0, void *a1);
void vec3_add_rotated_offset(float *a0, float *a1, float *a2);
void mtx_scale_xyz(void *a0, float a1);
void effect_color_flash_start(void *a0, int a1);
void effect_screen_fade_gray_start(void *a0, int a1, int a2, float a3, float a4);
void effect_zoom_blur_start(void *a0, int a1);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void magus_summon_prepare_sky_backdrop(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s = &w->sub[11];

    particle_mgr_start(g_particle_mgr, s, 0xB, 0, 0, 0, 0.01f);
    copy_vec(s->pos, w->q1A00);
    s->pos[1] -= 5000.0f;
    s->fC4 = w->f2270;
}

void magus_summon_show_sky_backdrop(void)
{
    Ovl09633Work *w = g_scene_work;

    w->wF44 = 0;
    copy_vec(w->sub[11].pos, w->q1A00);
    magus_summon_set_back_color(0x40, 0x50, 0x80);
}

void magus_summon_restore_battle_backdrop(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s = &w->sub[10];
    int col[4];

    particle_mgr_free(g_particle_mgr, &w->sub[11]);
    particle_mgr_start(g_particle_mgr, s, 0xA, 0, 0, 0, 0.01f);
    copy_vec(s->pos, w->q1A00);
    s->pos[1] -= 100.0f;
    s->fC4 = w->f2270;
    effect_get_saved_back_color(col);
    magus_summon_set_back_color(col[0], col[1], col[2]);
    effect_screen_fade_gray_start(w->b1BF0, 0x1E, 0, 0.0f, 0.34f);
}

void magus_summon_start_magic_circle(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s = &w->sub[9];
    float ang;

    particle_mgr_free(g_particle_mgr, &w->sub[10]);
    particle_mgr_start(g_particle_mgr, s, 9, 0, 0, 0, 0.008f);
    copy_vec(s->pos, w->q1A00);
    ang = w->f2270 + 3.1415927f;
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
    float rot[4];
    float ofs[4];
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;
    float ang;

    rot[0] = 0.0f;
    rot[1] = w->f2270;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    s = &w->sub[8];
    particle_mgr_start(g_particle_mgr, s, 8, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->q1A00);
    ofs[0] = -16.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, s->pos, ofs);
    copy_vec(w->q1950, s->pos);
    ang = w->f2270 - 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->fC4 = ang;
    s->pos[1] -= 0.5f;

    s = &w->sub[7];
    particle_mgr_start(g_particle_mgr, s, 7, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->q1A00);
    ofs[0] = 0.0f;
    ofs[2] = 15.5f;
    vec3_add_rotated_offset(rot, s->pos, ofs);
    copy_vec(w->q1970, s->pos);
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;

    s = &w->sub[6];
    particle_mgr_start(g_particle_mgr, s, 6, 0, 0, 0, 0.013f);
    copy_vec(s->pos, w->q1A00);
    ofs[0] = 16.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, s->pos, ofs);
    copy_vec(w->q1990, s->pos);
    ang = w->f2270 + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s->fC4 = ang;
    s->pos[1] -= 0.5f;
}

void magus_summon_scale_in_sisters_task(Ovl09633Arg *a0)
{
    Ovl09633Work *w = g_scene_work;
    float t;
    float u;

    if (a0->cnt > 0) {
        a0->cnt--;
    }
    t = (float)a0->cnt / 20.0f;
    effect_target_make_scale_rot_mtx(3, w->b1880[0], w->b19A0[0]);
    u = 1.0f - t;
    mtx_scale_xyz(w->b1880[0], u * 2.2f + t * 0.0f);
    effect_target_set_org_mtx_scale(3, u * 2.2f + t * 0.0001f);
    effect_target_make_scale_rot_mtx(4, w->b1880[1], w->b19A0[1]);
    mtx_scale_xyz(w->b1880[1], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(4, u * 2.0f + t * 0.0001f);
    effect_target_make_scale_rot_mtx(5, w->b1880[2], w->b19A0[2]);
    mtx_scale_xyz(w->b1880[2], u * 2.0f + t * 0.0f);
    effect_target_set_org_mtx_scale(5, u * 2.0f + t * 0.0001f);
}

void magus_summon_start_sister_auras(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;

    s = &w->sub2[0];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->q1950);
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;

    s = &w->sub2[1];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->q1970);
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;

    s = &w->sub2[2];
    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.007f);
    copy_vec(s->pos, w->q1990);
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;
}

void magus_summon_reveal_sister_center(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;
    ColorTrack *oa;
    ScreenProjection *ob;

    particle_mgr_free(g_particle_mgr, &w->sub[5]);
    particle_mgr_free(g_particle_mgr, &w->sub[8]);
    particle_mgr_free(g_particle_mgr, &w->sub[7]);
    particle_mgr_free(g_particle_mgr, &w->sub[6]);

    s = &w->sub[1];
    particle_mgr_start(g_particle_mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->pos, w->q1970);
    s->fC4 = w->f2270;
    s->pos[1] -= 12.0f;

    oa = &w->objA[0];
    oa->delay = 0xA;
    oa->start[2] = 0x80;
    oa->start[1] = 0x80;
    oa->start[0] = 0x80;
    oa->start[3] = 0x80;
    oa->blend = 0x48;
    oa->end[3] = 0;
    oa->end[2] = 0;
    oa->end[1] = 0;
    oa->end[0] = 0;
    oa->fix = 0;
    effect_color_flash_start(oa, 0xA);

    ob = &w->objB[0];
    ob->rgba[0] = 0x80;
    ob->rgba[1] = 0x80;
    ob->rgba[2] = 0x80;
    ob->rgba[3] = 0x40;
    ob->mode = 4;
    ob->params[0] = 0.02f;
    ob->params[1] = 0.01f;
    ob->target = 0;
    ob->w110 = 0;
    ob->params[2] = 0;
    effect_zoom_blur_start(ob, 0x32);

    effect_screen_fade_gray_start(w->b1BF0, 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;
    ColorTrack *oa;
    ScreenProjection *ob;

    s = &w->sub[2];
    particle_mgr_start(g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->pos, w->q1950);
    s->fC4 = w->f2270;
    s->pos[1] -= 10.0f;

    oa = &w->objA[0];
    oa->delay = 0xA;
    oa->start[2] = 0x80;
    oa->start[1] = 0x80;
    oa->start[0] = 0x80;
    oa->start[3] = 0x80;
    oa->blend = 0x48;
    oa->end[3] = 0;
    oa->end[2] = 0;
    oa->end[1] = 0;
    oa->end[0] = 0;
    oa->fix = 0;
    effect_color_flash_start(oa, 0xA);

    ob = &w->objB[1];
    ob->rgba[3] = 0x40;
    ob->rgba[0] = 0x80;
    ob->rgba[1] = 0x80;
    ob->rgba[2] = 0x80;
    ob->mode = 4;
    ob->params[0] = 0.02f;
    ob->params[1] = 0.01f;
    ob->target = 0;
    ob->w110 = 0;
    ob->params[2] = 0;
    effect_zoom_blur_start(ob, 0x32);

    effect_screen_fade_gray_start(w->b1BB0, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1BF0, 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;
    ColorTrack *oa;
    ScreenProjection *ob;

    s = &w->sub[3];
    particle_mgr_start(g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->pos, w->q1990);
    s->fC4 = w->f2270;
    s->pos[1] -= 6.0f;

    oa = &w->objA[0];
    oa->delay = 0xA;
    oa->start[2] = 0x80;
    oa->start[1] = 0x80;
    oa->start[0] = 0x80;
    oa->start[3] = 0x80;
    oa->blend = 0x48;
    oa->end[3] = 0;
    oa->end[2] = 0;
    oa->end[1] = 0;
    oa->end[0] = 0;
    oa->fix = 0;
    effect_color_flash_start(oa, 0xA);

    ob = &w->objB[2];
    ob->rgba[3] = 0x40;
    ob->rgba[0] = 0x80;
    ob->rgba[1] = 0x80;
    ob->rgba[2] = 0x80;
    ob->mode = 4;
    ob->params[0] = 0.02f;
    ob->params[1] = 0.01f;
    ob->target = 0;
    ob->w110 = 0;
    ob->params[2] = 0;
    effect_zoom_blur_start(ob, 0x32);

    effect_screen_fade_gray_start(w->b1BB0, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1BF0, 0x14, 0xA, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float rot[4];
    float ofs[4];
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;
    ColorTrack *oa;

    s = &w->sub[0];
    particle_mgr_start(g_particle_mgr, s, 0, 0, 0, 0, 0.01f);
    copy_vec(s->pos, w->q1A00);
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;

    oa = &w->objA[1];
    oa->start[2] = 0xFF;
    oa->start[1] = 0xFF;
    oa->start[0] = 0xFF;
    oa->start[3] = 0x80;
    oa->end[3] = 0;
    oa->end[2] = 0;
    oa->end[1] = 0;
    oa->end[0] = 0;
    oa->delay = 0;
    oa->blend = 0x48;
    oa->fix = 0;
    effect_color_flash_start(oa, 0x2D);

    rot[0] = 0.0f;
    rot[1] = w->f2270;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    copy_vec(w->q1950, w->q1A00);
    ofs[0] = -8.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, w->q1950, ofs);

    copy_vec(w->q1970, w->q1A00);
    ofs[0] = 0.0f;
    ofs[2] = 13.0f;
    vec3_add_rotated_offset(rot, w->q1970, ofs);

    copy_vec(w->q1990, w->q1A00);
    ofs[0] = 8.5f;
    ofs[2] = -0.8f;
    vec3_add_rotated_offset(rot, w->q1990, ofs);
}

void magus_summon_start_glide_in(void)
{
    float *d;
    float (*q1A40)[4];
    float rot[4];
    float ofs[4];
    Ovl09633Work *w = g_scene_work;
    Ovl09633Sub *s;

    rot[0] = 0.0f;
    rot[1] = w->f2270;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[1] = 0.0f;
    ofs[3] = 1.0f;

    copy_vec(w->q1A10[0], w->q1950);
    copy_vec(w->q1A40[0], w->q1A00);
    ofs[0] = -16.5f;
    ofs[2] = -20.0f;
    vec3_add_rotated_offset(rot, w->q1A40[0], ofs);

    copy_vec(w->q1A10[1], w->q1970);
    copy_vec(w->q1A40[1], w->q1A00);
    ofs[0] = 0.0f;
    ofs[2] = -25.0f;
    vec3_add_rotated_offset(rot, w->q1A40[1], ofs);

    d = w->q1A10[2];
    copy_vec(d, w->q1990);
    copy_vec(w->q1A40[2], w->q1A00);
    ofs[0] = 16.5f;
    ofs[2] = -20.0f;
    vec3_add_rotated_offset(rot, w->q1A40[2], ofs);

    w->timer[0] = 0x43;
    w->timer[1] = 0x1C;
    w->timer[2] = 0x23;

    s = &w->sub2[3];
    particle_mgr_start(g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    {
        q1A40 = w->q1A40;
        d = s->pos;
        copy_vec(d, q1A40[0]);
    }
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;

    s = &w->sub2[4];
    particle_mgr_start(g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    {
        d = s->pos;
        copy_vec(d, q1A40[1]);
    }
    s->fC4 = w->f2270;
    s->pos[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    float v[3][4];
    Ovl09633Work *w = g_scene_work;
    /* DEBT(REG): Use a0 for the source vector. */
    register float *dp __asm__("$4") = g_glide_in_frames;
    float *v1 = v[1];
    /* DEBT(REG): Keep the first destination vector in t3. */
    register float *p1950 __asm__("$11") = w->q1950;
    float *p1970 = w->q1970;
    float *p1990 = w->q1990;
    float *v2 = v[2];
    float (*vp)[4] = v;
    int i;
    int *tp = w->timer;

    for (i = 0; i < 3; i++) {
        float t;
        float u;
        if (*tp > 0) {
            (*tp)--;
        }
        t = (float)*tp / *dp;
        u = 1.0f - t;
        (*vp)[0] = w->q1A40[0][0] * u + w->q1A10[0][0] * t;
        (*vp)[1] = w->q1A40[0][1];
        (*vp)[2] = w->q1A40[0][2] * u + w->q1A10[0][2] * t;
        (*vp)[3] = 1.0f;
        dp++;
        tp++;
        w = (Ovl09633Work *)((u8 *)w + 0x10);
        vp++;
    }

    copy_vec(p1950, v[0]);
    copy_vec(p1970, v1);
    copy_vec(p1990, v2);
}
