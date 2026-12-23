#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

void zanmato_screen_slash_diag_sync_cam(u8 *a0)
{
    u8 m0[0x40];
    u8 m1[0x40];
    float v[4];
    u8 *p80 = a0 + 0x80;
    float s;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(p80, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(a0 + 0xD0, p80, v);
    *(float *)(a0 + 0xDC) = 1.0f;
    sceVu0UnitMatrix(m1);
    sceVu0RotMatrixZ(m1, m1, 0.8796459436416626f);
    sceVu0MulMatrix(p80, p80, m1);
    s = effect_camera_get_depth_scale() * 0.0018f;
    *(float *)(a0 + 0x6C) = s;
    *(float *)(a0 + 0x68) = s;
    *(float *)(a0 + 0x64) = s;
    *(float *)(a0 + 0x60) = s;
}
