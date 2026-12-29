/* 09136 draw callbacks (236 B: 0x0D78 + 0x0DF0). */
#include "common.h"
#include "shared/battle/oef_texture.h"
#include "ffx/types.h"

extern HeapMgr *g_PppCurrentHeapMgr;
extern Oef2Hdr g_ovl_res;

extern void vu0_env_tri_draw(OmdH *, float (*)[4], unsigned long, int, int);

void blizzaga_draw_ice_outer_cb(ScriptWork *work, int arg)
{
    T6_LtRes *resources = g_PppCurrentHeapMgr->res;
    s16 *color = (s16 *)(work->data + 0x70);
    float (*matrix)[4] = work->screenMatrix;
    Oef2Texture *texture = oef2Texture(&g_ovl_res, 0);

    vu0_env_tri_draw(DISC_PTR(OmdH, resources[2].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}

void blizzaga_draw_ice_inner_cb(ScriptWork *work, int arg)
{
    T6_LtRes *resources = g_PppCurrentHeapMgr->res;
    s16 *color = (s16 *)(work->data + 0x90);
    float (*matrix)[4] = work->screenMatrix;
    Oef2Texture *texture = oef2Texture(&g_ovl_res, 0);

    vu0_env_tri_draw(DISC_PTR(OmdH, resources[17].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}
