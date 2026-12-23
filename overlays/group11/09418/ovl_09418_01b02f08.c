#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ovl_globals.h"
extern u16 D_01B00052;
extern char D_01B0E3E0[];
extern char D_01B0E3F0[];
extern char D_01B0E400[];
extern char D_01B0E410[];
extern char D_01B0E428[];
extern char D_01B0E440[];

extern int TkGetControlerHist(int, int, int);

u16 effect_debug_pad_transform_ctrl(float *pos, s32 *rot, float *scale)
{
    float dpos[4] __attribute__((aligned(16)));
    s32 drot[4] __attribute__((aligned(16)));
    float dscale[4] __attribute__((aligned(16)));
    float inv_mtx[16];
    float speed = 1.0f;

    D_01B00050 = TkGetControlerHist(1, 0, 0);
    D_01B00052 &= D_01B00050;
    D_01B00054 = D_01B00052;
    if (D_01B00054 & 0x40) {
        D_01B00056++;
        if (D_01B00056 >= 3) {
            D_01B00056 = 0;
        }
        if (D_01B00056 == 0) {
            func_002EF240(D_01B0E3E0);
        } else if (D_01B00056 == 1) {
            func_002EF240(D_01B0E3F0);
        } else if (D_01B00056 == 2) {
            func_002EF240(D_01B0E400);
        }
    }
    if (D_01B00054 & 0x10) {
        if (pos != 0) {
            func_002EF240(D_01B0E410, pos[0], pos[1], pos[2], pos[3]);
        }
        if (rot != 0) {
            func_002EF240(D_01B0E428, rot[0], rot[1], rot[2], rot[3]);
        }
        if (scale != 0) {
            func_002EF240(D_01B0E440, scale[0], scale[1], scale[2], scale[3]);
        }
    }
    if (D_01B00050 & 0x8) {
        speed *= 10.0f;
    }
    if (D_01B00056 < 2) {
        if (D_01B00054 & 0x4) {
            if (pos != 0) {
                pos[0] = pos[1] = pos[2] = 0.0f;
            }
            if (rot != 0) {
                rot[2] = 0;
                rot[1] = 0;
                rot[0] = 0;
            }
        }
        if (rot != 0 && (D_01B00050 & 0x80)) {
            *(u_long128 *)drot = 0;
            if (D_01B00050 & 0x8000) {
                drot[1] = (s32)((float)drot[1] - speed * 32768.0f * 0.015625f);
            } else if (D_01B00050 & 0x2000) {
                drot[1] = (s32)((float)drot[1] + speed * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += drot[1];
            }
            *(u_long128 *)dscale = 0;
            if (D_01B00050 & 0x1000) {
                dscale[1] = (float)((double)dscale[1] - (double)speed * 0.001);
            } else if (D_01B00050 & 0x4000) {
                dscale[1] = (float)((double)dscale[1] + (double)speed * 0.001);
            }
            if (scale != 0) {
                scale[0] += dscale[1];
                scale[1] += dscale[1];
                scale[2] += dscale[1];
            }
        } else {
            *(u_long128 *)dpos = 0;
            if (D_01B00050 & 0x8000) {
                dpos[0] -= speed;
            } else if (D_01B00050 & 0x2000) {
                dpos[0] += speed;
            }
            if (D_01B00050 & 0x20) {
                if (D_01B00050 & 0x1000) {
                    dpos[1] -= speed;
                } else if (D_01B00050 & 0x4000) {
                    dpos[1] += speed;
                }
            } else {
                if (D_01B00050 & 0x1000) {
                    dpos[2] += speed;
                } else if (D_01B00050 & 0x4000) {
                    dpos[2] -= speed;
                }
            }
            if (dpos[0] != 0.0f || dpos[1] != 0.0f || dpos[2] != 0.0f) {
                if (D_01B00056 != 0) {
                    dpos[3] = 0.0f;
                    sceVu0InversMatrix(inv_mtx, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(dpos, inv_mtx, dpos);
                }
                if (pos != 0) {
                    pos[0] += dpos[0];
                    pos[1] += dpos[1];
                    pos[2] += dpos[2];
                }
            }
        }
    }
    D_01B00052 = ~D_01B00050;
    return D_01B00054;
}
