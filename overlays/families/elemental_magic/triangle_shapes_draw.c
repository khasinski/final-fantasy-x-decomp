/* Shared 09128-family draw callbacks (236 B: 0x0BF0 + 0x0C68). */
#include "common.h"
#include "shared/battle/oef_texture.h"
#include "ffx/types.h"

extern HeapMgr *g_PppCurrentHeapMgr;
extern Oef2Hdr g_ovl_res;

extern void vu0_env_tri_draw(OmdH *, float (*)[4], unsigned long, int, int);

void effect_env_tri_draw_shape1(ScriptWork *work, int arg)
{
    T6_LtRes *resources = g_PppCurrentHeapMgr->res;
    s16 *color = (s16 *)(work->data + 0x90);
    float (*matrix)[4] = work->screenMatrix;
    Oef2Texture *texture = oef2Texture(&g_ovl_res, 3);

    vu0_env_tri_draw(DISC_PTR(OmdH, resources[1].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}

void effect_env_tri_draw_shape8(ScriptWork *work, int arg)
{
    T6_LtRes *resources = g_PppCurrentHeapMgr->res;
    s16 *color = (s16 *)(work->data + 0x90);
    float (*matrix)[4] = work->screenMatrix;
    Oef2Texture *texture = oef2Texture(&g_ovl_res, 3);

    vu0_env_tri_draw(DISC_PTR(OmdH, resources[8].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}
