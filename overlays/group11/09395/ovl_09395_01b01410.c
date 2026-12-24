#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ffx/oef2.h"
extern u8 g_reaper_org_mtx[];
extern void *g_model_draw_work_buf;
extern void *g_reaper_mdc;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

void mega_death_draw_glow_model(float f20)
{
    float mat0[4][4];
    float mat1[4][4];
    u8 param[0x70];
    void *s1;
    u8 alpha;

    s1 = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_TEXTURES, 5);
    sceVu0UnitMatrix(mat0);
    sceVu0UnitMatrix(mat1);
    mat0[0][0] = 0.0010000001f;
    mat0[1][1] = 0.0010000001f;
    mat0[2][2] = 0.0010000001f;
    memset(param, 0, 0x70);

    *(int *)(param + 0x00) = 0x1C;
    *(u8 *)(param + 0x18) = 0xC8;
    *(u8 *)(param + 0x19) = 0x1E;
    *(u8 *)(param + 0x1A) = 0x32;
    alpha = (u8)(u32)(f20 * 128.0f);
    *(u8 *)(param + 0x1B) = alpha;

    *(void **)(param + 0x28) = mat1;
    *(void **)(param + 0x24) = mat1;
    *(u8 *)(param + 0x4C) = 0x80;
    *(u8 *)(param + 0x08) = 0x44;
    *(u8 *)(param + 0x1F) = 0;
    *(u8 *)(param + 0x1E) = 0;
    *(u8 *)(param + 0x1D) = 0;
    *(u8 *)(param + 0x1C) = 0;
    *(u8 *)(param + 0x4D) = 0;
    *(u8 *)(param + 0x09) = 0;
    *(void **)(param + 0x04) = g_model_draw_work_buf;
    *(int *)(param + 0x14) = g_glow_uv_offset_v;
    *(int *)(param + 0x10) = g_glow_uv_offset_u;
    g_glow_uv_offset_u = g_glow_uv_offset_u + g_glow_uv_step_1 + g_glow_uv_step_2;

    op1_mdc_ref_nolight(g_reaper_mdc, param, g_reaper_org_mtx, 0, 0, s1, 0.0f, mat0);
}
