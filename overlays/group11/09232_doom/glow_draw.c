#include "shared/draw/mdc_draw.h"
#include "shared/battle/resident_api.h"
#include "reaper_state.h"
#include "ffx/oef2.h"
extern void *g_effect_oef2;
extern void *g_model_draw_work_buf;
extern MdcHdr *g_reaper_mdc;

int op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, void *envTex, float scale, void *envRootMatrix);

void doom_draw_glow_model(float opacity)
{
    float mat0[4][4];
    float mat1[4][4];
    OverlayDraw draw;
    void *tex;
    u8 alpha;

    tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 3);
    sceVu0UnitMatrix(mat0);
    sceVu0UnitMatrix(mat1);
    mat0[0][0] = 0.0010000001f;
    mat0[1][1] = 0.0010000001f;
    mat0[2][2] = 0.0010000001f;
    memset(&draw, 0, sizeof(draw));

    draw.flags = 0x1C;
    draw.red = 0xC8;
    draw.green = 0x1E;
    draw.blue = 0x32;
    alpha = (u8)(u32)(opacity * 128.0f);
    draw.alpha = alpha;

    draw.lightPositions = mat1;
    draw.lightColors = mat1;
    draw.baseLevel = 0x80;
    draw.alphaMode = 0x44;
    draw.specularAlpha = 0;
    draw.specularBlue = 0;
    draw.specularGreen = 0;
    draw.specularRed = 0;
    draw.lightLevel = 0;
    draw.alphaFix = 0;
    draw.packetStart = g_model_draw_work_buf;
    draw.v = g_glow_uv_offset_v;
    draw.u = g_glow_uv_offset_u;
    g_glow_uv_offset_u = g_glow_uv_offset_u + g_glow_uv_step_1 + g_glow_uv_step_2;

    op1_mdc_ref_nolight(g_reaper_mdc, mdcRequest(&draw), g_reaper_org_mtx, 0, 0, tex, 0.0f, mat0);
}
