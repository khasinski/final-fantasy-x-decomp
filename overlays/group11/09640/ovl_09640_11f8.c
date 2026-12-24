#include "vu0.h"
#include "screen_projection.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "common.h"

#define VEC_COPY(dst, src) MMI_COPY_VEC_A3(dst, src)

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
} Eff260;

typedef struct {
    u8 pad00[0x260];
    Eff260 eff260;
    u8 pad340[0x80];
    Vec4 v3C0;
    u8 pad3D0[0x50];
    Vec4 v420;
    u8 pad430[0x10];
    Vec4 v440;
    Vec4 v450;
    u8 pad460[0x2C];
    BlurTrack sub48C;
    u8 pad4A8[0x30];
    ParticleShake sub4D8;
    u8 pad508[0x08];
    u8 sub510[0x40];
    u8 sub550[0x70];
    ScreenProjection sub5C0;
    u8 pad700[0x40];
    float f740;
} Work09640_09640;

extern u8 g_particle_mgr[];
extern Work09640_09640 *g_scene_work;

extern void Sg_SetFocus(int, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_zoom_blur_start(void *, int);

void rock_swirl_darken_and_focus(void)
{
    Work09640_09640 *s0 = g_scene_work;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(s0->sub510, 20, 0, 1.0f, 0.5f);
}

void rock_swirl_burst_and_zoom_blur(void)
{
    Work09640_09640 *s1 = g_scene_work;
    Eff260 *s2 = &s1->eff260;
    BlurTrack *a48c;
    ParticleShake *s0;
    ScreenProjection *v0;
    float y;
    s32 n50;

    particle_mgr_start(g_particle_mgr, s2, 2, 0.3f, 21, 0, 0);
    VEC_COPY(&s1->eff260.vD0, &s1->v450);
    {
        float f0 = s2->vD0.y;
        float f2;
        s32 n40;
        float f3;
        float f9;
        a48c = &s1->sub48C;
        f2 = 2.0f;
        n40 = 40;
        f3 = s1->f740;
        n50 = 50;
        f0 = f0 - f2;
        f9 = 9.0f;
        s0 = &s1->sub4D8;
        *(float *)&s2->fC4 = f3;
        s1->sub48C.onFinish = 0;
        *(float *)&s2->vD0.y = f0;
        a48c->start = n40;
        y = s1->v450.y;
        a48c->delay = n50;
        s1->v440.y = y;
        a48c->end = 0;
        s1->v420.y = y - f9;
        s1->v3C0.y = y - f9;
        effect_screen_blur_start(a48c, 1);
    }
    effect_screen_shake_start(s0, 25);
    s0->flags |= 3;
    s0->delay = 22;
    s0->curve[0][0] = 1.0f;
    s0->curve[0][1] = 1.0f;
    s0->curve[1][0] = 4.0f;
    s0->curve[1][2] = 0.0f;
    s0->curve[1][1] = 4.0f;
    s0->curve[0][2] = 0.0f;
    v0 = &s1->sub5C0;
    v0->rgba[0] = 128;
    v0->rgba[1] = 128;
    v0->rgba[2] = 128;
    v0->rgba[3] = 64;
    v0->mode = 2;
    v0->actor = -1;
    v0->target = 92;
    v0->w110 = 118;
    v0->params[1] = 0.05f;
    v0->params[0] = 0;
    v0->params[2] = 0;
    effect_zoom_blur_start(v0, 48);
    effect_screen_fade_gray_start(s1->sub550, 16, 180, 0.5f, 1.0f);
}

void rock_swirl_sync_anchor_y(void)
{
    Work09640_09640 *v1 = g_scene_work;
    float y = v1->v450.y;

    v1->v420.y = y;
    v1->v3C0.y = y;
}
