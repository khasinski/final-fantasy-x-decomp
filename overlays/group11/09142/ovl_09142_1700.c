#include "common.h"

#include "ovl_resident.h"
extern float g_glow_local_mtx[4][4], g_glow_light_mtx[4][4];
#include "../../types/OvlDraw70.h"
#include "externs.h"
extern OvlDraw70 g_glow_draw_req;
extern void *g_model_draw_work_buf;
extern void *g_reaper_mdc;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

void death_draw_glow_model(float f20)
{
    void *s1;

    s1 = op_oef2_a_get(g_effect_oef2, 2, 3);
    sceVu0UnitMatrix(g_glow_local_mtx);
    sceVu0UnitMatrix(g_glow_light_mtx);
    g_glow_local_mtx[0][0] = 0.0010000001f;
    g_glow_local_mtx[1][1] = 0.0010000001f;
    g_glow_local_mtx[2][2] = 0.0010000001f;
    g_glow_draw_req.w00 = 0x1C;
    g_glow_draw_req.b18 = 0xC8;
    g_glow_draw_req.b19 = 0x1E;
    g_glow_draw_req.b1A = 0x32;
    g_glow_draw_req.b1B = (u8)(u32)(f20 * 128.0f);
    g_glow_draw_req.b1F = 0;
    g_glow_draw_req.b1E = 0;
    g_glow_draw_req.b1D = 0;
    g_glow_draw_req.b1C = 0;
    g_glow_draw_req.p28 = g_glow_light_mtx;
    g_glow_draw_req.p24 = g_glow_light_mtx;
    g_glow_draw_req.b4C = 0x80;
    g_glow_draw_req.b08 = 0x44;
    g_glow_draw_req.b4D = 0;
    g_glow_draw_req.b09 = 0;
    g_glow_draw_req.p04 = g_model_draw_work_buf;
    g_glow_draw_req.w14 = g_glow_uv_offset_v;
    g_glow_draw_req.w10 = g_glow_uv_offset_u;
    *(volatile int *)&g_glow_uv_offset_u = g_glow_uv_offset_u + g_glow_uv_step_1 + g_glow_uv_step_2;
    op1_mdc_ref_nolight(g_reaper_mdc, &g_glow_draw_req, g_reaper_org_mtx, 0, 0, s1, 0.0f, g_glow_local_mtx);
}
