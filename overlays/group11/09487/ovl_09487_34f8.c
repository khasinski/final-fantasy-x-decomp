#include "common.h"

#include "ovl_resident.h"
typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

#include "../../types/OvlDraw70.h"
#include "externs.h"

extern void *g_reaper_mdc;
extern void *g_model_draw_work_buf;
extern void *g_effect_oef2;
extern u8 g_reaper_anchor_mtx[];
extern int g_glow_uv_offset_u;
extern int g_glow_uv_offset_v;
extern int g_glow_uv_step_1;
extern int g_glow_uv_step_2;

int op1_mdc_ref_nolight(void *mdc, void *req, void *matrix, void *camera, void *screen, void *texture, float scale, void *localMatrix);

static __inline__ void set_draw(OvlDraw70 *d, void **tex, int *frame, int intensity, int blend)
{
    d->p04 = *tex;
    d->b4C = intensity;
    d->b08 = blend;
    d->w14 = *frame;
}

static __inline__ void scroll(int *offset, int step1, int step2)
{
    *offset = *offset + step1 + step2;
}

void death_fury_draw_glow_model(float alpha) {
    Mat4 model_mtx;
    Mat4 ref_mtx;
    Mat4 ident_mtx;
    OvlDraw70 d;
    Mat4 scale_mtx;
    void *res;

    res = op_oef2_a_get(g_effect_oef2, 2, 5);
    sceVu0UnitMatrix(ref_mtx);
    sceVu0UnitMatrix(ident_mtx);
    ref_mtx[0][0] = 0.0010000001f;
    ref_mtx[1][1] = 0.0010000001f;
    ref_mtx[2][2] = 0.0010000001f;
    memset(&d, 0, sizeof(d));
    d.w00 = 28;
    d.b18 = 200;
    d.b19 = 30;
    d.b1A = 50;
    d.b1B = (u8)(alpha * 128.0f);
    set_draw(&d, &g_model_draw_work_buf, &g_glow_uv_offset_v, -128, 68);
    d.b1F = 0;
    d.b1E = 0;
    d.b1D = 0;
    d.b1C = 0;
    d.b4D = 0;
    d.b09 = 0;
    d.w10 = g_glow_uv_offset_u;
    scroll(&g_glow_uv_offset_u, g_glow_uv_step_1, g_glow_uv_step_2);

    d.p28 = ident_mtx;
    d.p24 = ident_mtx;
    mtx_make_scale_uniform(scale_mtx, g_reaper_scale * 0.0010000001f);
    sceVu0MulMatrix(model_mtx, g_reaper_anchor_mtx, scale_mtx);
    op1_mdc_ref_nolight(g_reaper_mdc, &d, model_mtx, 0, 0, res, 0.0f, ref_mtx);
}
