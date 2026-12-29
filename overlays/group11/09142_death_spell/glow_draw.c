#include "common.h"

#include "shared/battle/resident_api.h"
extern float g_glow_local_mtx[4][4], g_glow_light_mtx[4][4];
#include "families/death_magic/glow_model_draw.h"
#include "families/death_magic/reaper_scene_globals.h"
#include "ffx/oef2.h"
extern OvlDraw70 g_glow_draw_req;
extern void *g_model_draw_work_buf;
extern void *g_reaper_mdc;

int op1_mdc_ref_nolight(void *mdc, void *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, void *envTex, float scale, void *envRootMatrix);

static __inline__ void scroll(int *offset, int step1, int step2)
{
    *offset = *offset + step1 + step2;
}

void death_draw_glow_model(float f20)
{
    void *s1;

    s1 = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 3);
    sceVu0UnitMatrix(g_glow_local_mtx);
    sceVu0UnitMatrix(g_glow_light_mtx);
    g_glow_local_mtx[0][0] = 0.0010000001f;
    g_glow_local_mtx[1][1] = 0.0010000001f;
    g_glow_local_mtx[2][2] = 0.0010000001f;
    g_glow_draw_req.flags = 0x1C;
    g_glow_draw_req.red = 0xC8;
    g_glow_draw_req.green = 0x1E;
    g_glow_draw_req.blue = 0x32;
#ifdef FFX_EFFECT_JP
    g_glow_draw_req.alpha = (int)(f20 * 128.0f);
    g_glow_draw_req.workBuffer = g_model_draw_work_buf;
#else
    g_glow_draw_req.alpha = (u8)(u32)(f20 * 128.0f);
#endif
    g_glow_draw_req.specularAlpha = 0;
    g_glow_draw_req.specularBlue = 0;
    g_glow_draw_req.specularGreen = 0;
    g_glow_draw_req.specularRed = 0;
    g_glow_draw_req.lightPositions = g_glow_light_mtx;
    g_glow_draw_req.lightColors = g_glow_light_mtx;
    g_glow_draw_req.baseLevel = 0x80;
    g_glow_draw_req.blendAlpha = 0x44;
    g_glow_draw_req.lightLevel = 0;
    g_glow_draw_req.blendFix = 0;
#ifndef FFX_EFFECT_JP
    g_glow_draw_req.workBuffer = g_model_draw_work_buf;
#endif
    g_glow_draw_req.vOffset = g_glow_uv_offset_v;
    g_glow_draw_req.uOffset = g_glow_uv_offset_u;
    scroll(&g_glow_uv_offset_u, g_glow_uv_step_1, g_glow_uv_step_2);
    op1_mdc_ref_nolight(g_reaper_mdc, &g_glow_draw_req, g_reaper_org_mtx, 0, 0, s1, 0.0f, g_glow_local_mtx);
}
