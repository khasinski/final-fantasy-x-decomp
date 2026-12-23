#include "common.h"

#include "ovl_resident.h"
extern float D_01B04680[4][4], D_01B046C0[4][4];
#include "../../types/OvlDraw70.h"
#include "externs.h"
extern OvlDraw70 D_01B00E90;
extern void *D_01B00854;
extern void *D_01B00828;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

void death_draw_glow_model(float f20)
{
    void *s1;

    s1 = op_oef2_a_get(D_01B00860, 2, 3);
    sceVu0UnitMatrix(D_01B04680);
    sceVu0UnitMatrix(D_01B046C0);
    D_01B04680[0][0] = 0.0010000001f;
    D_01B04680[1][1] = 0.0010000001f;
    D_01B04680[2][2] = 0.0010000001f;
    D_01B00E90.w00 = 0x1C;
    D_01B00E90.b18 = 0xC8;
    D_01B00E90.b19 = 0x1E;
    D_01B00E90.b1A = 0x32;
    D_01B00E90.b1B = (u8)(u32)(f20 * 128.0f);
    D_01B00E90.b1F = 0;
    D_01B00E90.b1E = 0;
    D_01B00E90.b1D = 0;
    D_01B00E90.b1C = 0;
    D_01B00E90.p28 = D_01B046C0;
    D_01B00E90.p24 = D_01B046C0;
    D_01B00E90.b4C = 0x80;
    D_01B00E90.b08 = 0x44;
    D_01B00E90.b4D = 0;
    D_01B00E90.b09 = 0;
    D_01B00E90.p04 = D_01B00854;
    D_01B00E90.w14 = D_01B00F04;
    D_01B00E90.w10 = D_01B00F00;
    *(volatile int *)&D_01B00F00 = D_01B00F00 + D_01B00F08 + D_01B00F0C;
    op1_mdc_ref_nolight(D_01B00828, &D_01B00E90, D_01B00AF0, 0, 0, s1, 0.0f, D_01B04680);
}
