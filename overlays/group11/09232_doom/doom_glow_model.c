#include "shared/draw/mdc_draw.h"
#include "shared/battle/resident_api.h"
#include "doom_scene_state.h"
#include "ffx/oef2.h"

extern void *g_effect_oef2;
extern void *g_model_draw_work_buf;

int op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, void *envTex, float scale, void *envRootMatrix);

void doom_draw_glow_model(float opacity) {
    float scale[4][4] __attribute__((aligned(16)));
    float lights[4][4] __attribute__((aligned(16)));
    OverlayDraw draw;
    void *env_tex;

    env_tex = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 3);
    sceVu0UnitMatrix(scale);
    sceVu0UnitMatrix(lights);
    scale[0][0] = 0.00100000005f;
    scale[1][1] = 0.00100000005f;
    scale[2][2] = 0.00100000005f;
    memset(&draw, 0, sizeof(draw));

    draw.flags = 28;
    draw.red = 200;
    draw.green = 30;
    draw.blue = 50;
    draw.alpha = (s32)(opacity * 128.0f);
    draw.packetStart = g_model_draw_work_buf;
    draw.baseLevel = 128;
    draw.alphaMode = 68;
    draw.v = g_glow_uv_offset_v;
    draw.specularAlpha = 0;
    draw.specularBlue = 0;
    draw.specularGreen = 0;
    draw.specularRed = 0;
    draw.lightLevel = 0;
    draw.alphaFix = 0;
    draw.lightPositions = lights;
    draw.lightColors = lights;
    draw.u = g_glow_uv_offset_u;
    g_glow_uv_offset_u = g_glow_uv_offset_u + g_glow_uv_step_1 + g_glow_uv_step_2;

    op1_mdc_ref_nolight(g_reaper_mdc, mdcRequest(&draw), g_reaper_org_mtx, 0, 0, env_tex, 0.0f, scale);
}
