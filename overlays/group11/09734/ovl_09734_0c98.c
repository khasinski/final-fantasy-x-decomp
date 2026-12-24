#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    s32 w00;
    s32 w04;
    u8 b08;
    u8 b09;
    u8 pad0A[6];
    s32 w10;
    s32 w14;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    void *p20;
    void *p24;
    void *p28;
    u8 pad2C[0x20];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} Ovl09734Param;

extern void *g_effect_oef2;
extern s32 g_model_draw_work_buf;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

void doom_draw_glow_model(float arg0) {
    float mat0[4][4] __attribute__((aligned(16)));
    float mat1[4][4] __attribute__((aligned(16)));
    Ovl09734Param param;
    void *s3;
    s32 s2;

    s3 = op_oef2_a_get(g_effect_oef2, 2, 3);
    sceVu0UnitMatrix(mat0);
    sceVu0UnitMatrix(mat1);
    mat0[0][0] = 0.00100000005f;
    mat0[1][1] = 0.00100000005f;
    mat0[2][2] = 0.00100000005f;
    memset(&param, 0, 112);

    param.w00 = 28;
    param.b18 = 200;
    param.b19 = 30;
    param.b1A = 50;
    param.b1B = (s32)(arg0 * 128.0f);
    param.w04 = g_model_draw_work_buf;
    param.b4C = 128;
    param.b08 = 68;
    param.w14 = g_glow_uv_offset_v;
    param.b1F = 0;
    param.b1E = 0;
    param.b1D = 0;
    param.b1C = 0;
    param.b4D = 0;
    param.b09 = 0;
    param.p28 = mat1;
    param.p24 = mat1;
    param.w10 = g_glow_uv_offset_u;
    g_glow_uv_offset_u = g_glow_uv_offset_u + g_glow_uv_step_1 + g_glow_uv_step_2;

    op1_mdc_ref_nolight(g_reaper_mdc, &param, g_reaper_org_mtx, 0, 0, s3, 0.0f, mat0);
}
