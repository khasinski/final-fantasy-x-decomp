#include "ovl_resident.h"
#include "externs.h"
/* Shared 09724/09484 callback pair (140 B + 132 B). */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad00[0x5C];
    void *w5C;
    u8 pad60[0x1DC];
    void *w23C;
} OvlGfx;

typedef struct {
    u8 pad00[0x20];
    OvlGfx *p20;
} OvlSys;

typedef struct {
    u8 pad00[0x06];
    u16 h06;
} Ovl09724Sub;

typedef struct {
    u8 pad00[0x50];
    u8 s50[0xC0];
    Ovl09724Sub sub110;
    u8 pad118[0x18];
    Ovl09724Sub sub130;
} OvlCbObj;

extern OvlSys *g_PppCurrentHeapMgr;

extern void vu0_env_tri_set_rot(float, float);
extern void vu0_env_tri_draw(void *, void *, long, int, int);

void effect_env_tri_draw_shape1_rot094(OvlCbObj *a0)
{
    void *p50;
    Ovl09724Sub *sub;
    OvlGfx *gfx;
    long *p;

    vu0_env_tri_set_rot(0.94f, g_env_tri_rot_y);
    p50 = a0->s50;
    sub = &a0->sub110;
    gfx = g_PppCurrentHeapMgr->p20;
    p = (long *)op_oef2_a_get(&g_ovl_res, 2, 0);
    vu0_env_tri_draw(gfx->w5C, p50, *p, (short)sub->h06 >> 7, 1);
}

void effect_env_tri_draw_shape8_rot0(OvlCbObj *a0)
{
    void *p50;
    Ovl09724Sub *sub;
    OvlGfx *gfx;
    long *p;

    vu0_env_tri_set_rot(0.0f, g_env_tri_rot_y);
    p50 = a0->s50;
    sub = &a0->sub130;
    gfx = g_PppCurrentHeapMgr->p20;
    p = (long *)op_oef2_a_get(&g_ovl_res, 2, 0);
    vu0_env_tri_draw(gfx->w23C, p50, *p, (short)sub->h06 >> 7, 1);
}
