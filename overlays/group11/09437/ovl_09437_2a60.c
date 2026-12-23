#include "common.h"

#include "ovl_resident.h"
extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);

void blitz_ace_speedlines_update(u8 *s2)
{
    float m0[4][4];
    float m1[4][4];
    float v[4];
    float sc;
    s32 f;

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(s2 + 0x80, m1);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(s2 + 0xD0, s2 + 0x80, v);
    *(float *)(s2 + 0xDC) = 1.0f;
    sc = effect_camera_get_depth_scale() * 0.001f;
    *(float *)(s2 + 0x6C) = sc;
    *(float *)(s2 + 0x68) = sc;
    *(float *)(s2 + 0x64) = sc;
    *(float *)(s2 + 0x60) = sc;
    f = *(s32 *)(s2 + 0x118);
    if (f < 9) {
        s32 d = 8;
        s32 c = (f << 12) / d;
        *(s16 *)(s2 + 0x76) = c;
        *(s16 *)(s2 + 0x74) = c;
        *(s16 *)(s2 + 0x72) = c;
        *(s16 *)(s2 + 0x70) = c;
    }
    if (f >= 0x1C) {
        s32 n = *(s32 *)(s2 + 0x120);
        s32 c;
        if (n > 0) {
            n--;
            *(s32 *)(s2 + 0x120) = n;
        }
        c = (n << 12) / 6;
        *(s16 *)(s2 + 0x76) = c;
        *(s16 *)(s2 + 0x74) = c;
        *(s16 *)(s2 + 0x72) = c;
        *(s16 *)(s2 + 0x70) = c;
    }
}
