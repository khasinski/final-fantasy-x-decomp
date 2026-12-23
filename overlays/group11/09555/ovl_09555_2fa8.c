#include "screen_projection.h"
#include "color_track.h"
#include "common.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float pos[4];
    u8 padE0[0x50];
} Sub130_09555_2fa8;

typedef struct {
    Sub130_09555_2fa8 sub[12];       /* 0x000..0xE40 */
    u8 padE40[0x5F0];
    Sub130_09555_2fa8 sub2[2];       /* 0x1430..0x1690 */
    u8 pad1690[0x320];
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
    float v1A70[3][4];
    float v1AA0[3][4];
    ColorTrack objA[2];         /* 0x1AD0, 0x1B70 */
    u8 b1C10[0x40];
    u8 b1C50[0xB0];
    ScreenProjection objB[3];         /* 0x1D00, 0x1E40, 0x1F80 */
    u8 pad20C0[0x230];
    float f22F0;          /* 0x22F0 */
    u8 pad22F4[0xC];
    s32 timer[3];         /* 0x2300 */
    s32 w230C;            /* 0x230C */
} Work9555_09555_2fa8;

extern float g_glide_in_frames[];
extern Work9555_09555_2fa8 *g_scene_work;

extern int particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_zoom_blur_start(void *, s32);

void magus_summon_reveal_sister_center(void)
{
    Work9555_09555_2fa8 *w = g_scene_work;
    u8 *mgr = g_particle_mgr;
    Sub130_09555_2fa8 *s;
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_free(mgr, &w->sub[5]);
    particle_mgr_free(mgr, &w->sub[8]);
    particle_mgr_free(mgr, &w->sub[7]);
    particle_mgr_free(mgr, &w->sub[6]);

    s = &w->sub[1];
    particle_mgr_start(mgr, s, 1, 6, 0, 0, 0.01f);
    copy_vec(s->pos, w->v19D0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 12.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[0];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_left(void)
{
    Work9555_09555_2fa8 *w = g_scene_work;
    Sub130_09555_2fa8 *s = &w->sub[2];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(g_particle_mgr, s, 2, 6, 0, 0, 0.012f);
    copy_vec(s->pos, w->v19B0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 10.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[1];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C10, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_reveal_sister_right(void)
{
    Work9555_09555_2fa8 *w = g_scene_work;
    Sub130_09555_2fa8 *s = &w->sub[3];
    ColorTrack *a;
    ScreenProjection *b;

    particle_mgr_start(g_particle_mgr, s, 3, 6, 0, 0, 0.008f);
    copy_vec(s->pos, w->v19F0);
    s->fC4 = w->f22F0;
    s->pos[1] -= 6.0f;

    a = &w->objA[0];
    a->delay = 10;
    a->start[2] = 0x80;
    a->start[1] = 0x80;
    a->start[0] = 0x80;
    a->start[3] = 0x80;
    a->blend = 0x48;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->fix = 0;
    effect_color_flash_start(a, 10);

    b = &w->objB[2];
    b->rgba[0] = 0x80;
    b->rgba[1] = 0x80;
    b->rgba[2] = 0x80;
    b->rgba[3] = 0x40;
    b->mode = 4;
    b->params[0] = 0.02f;
    b->params[1] = 0.01f;
    b->target = 0;
    b->w110 = 0;
    b->params[2] = 0;
    effect_zoom_blur_start(b, 50);

    effect_screen_fade_gray_start(w->b1C10, 1, 0, 1.0f, 0.34f);
    effect_screen_fade_gray_start(w->b1C50, 20, 10, 0.34f, 1.0f);
}

void magus_summon_start_trio_formation(void)
{
    float v00[4];
    float v10[4];
    Work9555_09555_2fa8 *w = g_scene_work;
    ColorTrack *a;

    particle_mgr_start(g_particle_mgr, &w->sub[0], 0, 0, 0, 0, 0.01f);
    copy_vec(w->sub[0].pos, w->v1A60);
    w->sub[0].fC4 = w->f22F0;
    w->sub[0].pos[1] -= 0.5f;

    a = &w->objA[1];
    a->start[2] = 0xFF;
    a->start[1] = 0xFF;
    a->start[0] = 0xFF;
    a->start[3] = 0x80;
    a->end[3] = 0;
    a->end[2] = 0;
    a->end[1] = 0;
    a->end[0] = 0;
    a->delay = 0;
    a->blend = 0x48;
    a->fix = 0;
    effect_color_flash_start(a, 0x2D);

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->v19B0, w->v1A60);
    v10[0] = -8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19B0, v10);

    copy_vec(w->v19D0, w->v1A60);
    v10[0] = 0.0f;
    v10[2] = 13.0f;
    vec3_add_rotated_offset(v00, w->v19D0, v10);

    copy_vec(w->v19F0, w->v1A60);
    v10[0] = 8.5f;
    v10[2] = -0.8f;
    vec3_add_rotated_offset(v00, w->v19F0, v10);
}

void magus_summon_start_glide_in(void)
{
    float v00[4];
    float v10[4];
    Work9555_09555_2fa8 *w = g_scene_work;
    Sub130_09555_2fa8 *s;

    v00[0] = 0.0f;
    v00[1] = w->f22F0;
    v00[2] = 0.0f;
    v00[3] = 0.0f;
    v10[1] = 0.0f;
    v10[3] = 1.0f;

    copy_vec(w->v1A70[0], w->v19B0);
    copy_vec(w->v1AA0[0], w->v1A60);
    v10[0] = -16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[0], v10);

    copy_vec(w->v1A70[1], w->v19D0);
    copy_vec(w->v1AA0[1], w->v1A60);
    v10[0] = 0.0f;
    v10[2] = -25.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[1], v10);

    copy_vec(w->v1A70[2], w->v19F0);
    copy_vec(w->v1AA0[2], w->v1A60);
    v10[0] = 16.5f;
    v10[2] = -20.0f;
    vec3_add_rotated_offset(v00, w->v1AA0[2], v10);

    w->timer[0] = 0x43;
    w->timer[1] = 0x1C;
    w->timer[2] = 0x23;

    s = &w->sub2[0];
    particle_mgr_start(g_particle_mgr, s, 0xD, 0x13, 0, 0, 0.015f);
    copy_vec(s->pos, w->v1AA0[0]);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;

    s = &w->sub2[1];
    particle_mgr_start(g_particle_mgr, s, 0xD, 0x1B, 0, 0, 0.015f);
    copy_vec(s->pos, w->v1AA0[1]);
    s->fC4 = w->f22F0;
    s->pos[1] -= 0.5f;
}

void magus_summon_update_glide_in(void)
{
    float v[3][4];
    Work9555_09555_2fa8 *w = g_scene_work;
    /* DEBT(REG): Use a0 for the source vector. */
    register float *dp __asm__("$4") = g_glide_in_frames;
    float *v1 = v[1];
    float *p19B0 = w->v19B0;
    float *p19D0 = w->v19D0;
    /* DEBT(REG): Keep the first work vector in t1. */
    register float *p19F0 __asm__("$9") = w->v19F0;
    float *v2 = v[2];
    float (*vp)[4] = v;
    s32 i;
    s32 *tp = w->timer;

    for (i = 0; i < 3; i++) {
        float t;
        float u;
        if (*tp > 0) {
            (*tp)--;
        }
        t = (float)*tp / *dp;
        u = 1.0f - t;
        (*vp)[0] = w->v1AA0[0][0] * u + w->v1A70[0][0] * t;
        (*vp)[1] = w->v1AA0[0][1];
        (*vp)[2] = w->v1AA0[0][2] * u + w->v1A70[0][2] * t;
        (*vp)[3] = 1.0f;
        dp++;
        tp++;
        w = (Work9555_09555_2fa8 *)((u8 *)w + 0x10);
        vp++;
    }

    copy_vec(p19B0, v[0]);
    copy_vec(p19D0, v1);
    copy_vec(p19F0, v2);
}
