#include "common.h"

#include "ovl_resident.h"
extern void g_fn_7c70(void *, void *);

void func_01B04B40(u8 *a0)
{
    u8 m0[0x40];
    u8 m1[0x40];
    float v[4];
    u8 *p80 = a0 + 0x80;

    g_fn_7c70(m0, m1);
    sceVu0InversMatrix(p80, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(a0 + 0xD0, p80, v);
    *(float *)(a0 + 0xDC) = 1.0f;
}
