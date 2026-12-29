/* Draw callbacks of the ice (09724 and 09484), like those of 09136. */
#include "common.h"
#include "shared/battle/oef_texture.h"
#include "ffx/types.h"
#include "triangle_state.h"

extern HeapMgr *g_PppCurrentHeapMgr;

extern void vu0_env_tri_set_rot(float, float);
extern void vu0_env_tri_draw(OmdH *, float (*)[4], unsigned long, int, int);

void effect_env_tri_draw_shape1_rot094(ScriptWork *work, int arg)
{
    T6_LtRes *resources;
    s16 *color;
    float (*matrix)[4];
    Oef2Texture *texture;

    vu0_env_tri_set_rot(0.94f, g_env_tri_rot_y);
    matrix = work->screenMatrix;
    color = (s16 *)(work->data + 0x70);
    resources = g_PppCurrentHeapMgr->res;
    texture = oef2Texture(&g_ovl_res, 0);
    vu0_env_tri_draw(DISC_PTR(OmdH, resources[2].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}

void effect_env_tri_draw_shape8_rot0(ScriptWork *work, int arg)
{
    T6_LtRes *resources;
    s16 *color;
    float (*matrix)[4];
    Oef2Texture *texture;

    vu0_env_tri_set_rot(0.0f, g_env_tri_rot_y);
    matrix = work->screenMatrix;
    color = (s16 *)(work->data + 0x90);
    resources = g_PppCurrentHeapMgr->res;
    texture = oef2Texture(&g_ovl_res, 0);
    vu0_env_tri_draw(DISC_PTR(OmdH, resources[17].shape), matrix, texture->header.tex0, color[3] >> 7, 1);
}
