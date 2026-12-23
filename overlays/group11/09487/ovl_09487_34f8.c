#include "common.h"

#include "ovl_resident.h"
typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

#include "../../types/OvlDraw70.h"
#include "externs.h"

extern void *D_01B00784;
extern void *D_01B007B8;
extern void *D_01B007C4;
extern u8 D_01B00A50[];
extern int D_01B03418;
extern int D_01B0341C;
extern int D_01B03420;
extern int D_01B03424;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

static __inline__ void set_draw(OvlDraw70 *d, void **tex, int *frame, int intensity, int blend)
{
    d->p04 = *tex;
    d->b4C = intensity;
    d->b08 = blend;
    d->w14 = *frame;
}

void death_fury_draw_glow_model(float f0) {
    Mat4 m0;
    Mat4 m1;
    Mat4 m2;
    OvlDraw70 d;
    Mat4 m3;
    void *res;

    res = op_oef2_a_get(D_01B007C4, 2, 5);
    sceVu0UnitMatrix(m1);
    sceVu0UnitMatrix(m2);
    m1[0][0] = 0.0010000001f;
    m1[1][1] = 0.0010000001f;
    m1[2][2] = 0.0010000001f;
    func_002EF0D0(&d, 0, sizeof(d));
    d.w00 = 28;
    d.b18 = 200;
    d.b19 = 30;
    d.b1A = 50;
    d.b1B = (u8)(f0 * 128.0f);
    set_draw(&d, &D_01B007B8, &D_01B0341C, -128, 68);
    d.b1F = 0;
    d.b1E = 0;
    d.b1D = 0;
    d.b1C = 0;
    d.b4D = 0;
    d.b09 = 0;
    d.w10 = D_01B03418;
    *(volatile int *)&D_01B03418 = D_01B03418 + D_01B03420 + D_01B03424;

    d.p28 = m2;
    d.p24 = m2;
    mtx_make_scale_uniform(m3, D_01B00760 * 0.0010000001f);
    sceVu0MulMatrix(m0, D_01B00A50, m3);
    op1_mdc_ref_nolight(D_01B00784, &d, m0, 0, 0, res, 0.0f, m1);
}
