#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern u16 D_01B00B50;
extern u16 D_01B00B52;
extern u16 D_01B00B54;
extern u8 D_01B00B56;
extern char D_01B02DE0[];
extern char D_01B02DF0[];
extern char D_01B02E00[];
extern char D_01B02E10[];
extern char D_01B02E28[];
extern char D_01B02E40[];

extern int TkGetControlerHist(int, int, int);

typedef unsigned int u128_t __attribute__((mode(TI)));

void effect_debug_pad_transform_ctrl(float *pos, int *rot, float *scale)
{
    float dp[4] __attribute__((aligned(16)));
    int dr[4] __attribute__((aligned(16)));
    float ds[4] __attribute__((aligned(16)));
    float mtx[16];
    float step = 1.0f;

    int buttons = TkGetControlerHist(1, 0, 0);

    D_01B00B50 = buttons;
    D_01B00B52 &= buttons;
    D_01B00B54 = D_01B00B52;

    if (D_01B00B54 & 0x40) {
        D_01B00B56++;
        if (D_01B00B56 >= 3) {
            D_01B00B56 = 0;
        }
        if (D_01B00B56 == 0) {
            func_002EF240(D_01B02DE0);
        } else if (D_01B00B56 == 1) {
            func_002EF240(D_01B02DF0);
        } else if (D_01B00B56 == 2) {
            func_002EF240(D_01B02E00);
        }
    }

    if (D_01B00B54 & 0x10) {
        if (pos != 0) {
            func_002EF240(D_01B02E10, (double)pos[0], (double)pos[1], (double)pos[2], (double)pos[3]);
        }
        if (rot != 0) {
            func_002EF240(D_01B02E28, rot[0], rot[1], rot[2], rot[3]);
        }
        if (scale != 0) {
            func_002EF240(D_01B02E40, (double)scale[0], (double)scale[1], (double)scale[2], (double)scale[3]);
        }
    }

    if (D_01B00B50 & 8) {
        step = 0.100000002f;
    }

    if (D_01B00B56 < 2) {
        if (D_01B00B54 & 4) {
            if (pos != 0) {
                float z = 0.0f;
                pos[2] = z;
                pos[1] = z;
                pos[0] = z;
            }
            if (rot != 0) {
                rot[2] = 0;
                rot[1] = 0;
                rot[0] = 0;
            }
        }

        if (rot != 0 && (D_01B00B50 & 0x80)) {
            *(u128_t *)dr = 0;
            if (D_01B00B50 & 0x8000) {
                dr[1] = (int)((float)dr[1] - step * 32768.0f * 0.015625f);
            } else if (D_01B00B50 & 0x2000) {
                dr[1] = (int)((float)dr[1] + step * 32768.0f * 0.015625f);
            }
            if (rot != 0) {
                rot[1] += dr[1];
            }

            *(u128_t *)ds = 0;
            if (D_01B00B50 & 0x1000) {
                ds[1] = (float)((double)ds[1] + (double)step * 0.0010000000000000002);
            } else if (D_01B00B50 & 0x4000) {
                ds[1] = (float)((double)ds[1] - (double)step * 0.0010000000000000002);
            }
            if (scale != 0) {
                scale[0] += ds[1];
                scale[1] += ds[1];
                scale[2] += ds[1];
            }
        } else {
            *(u128_t *)dp = 0;
            if (D_01B00B50 & 0x8000) {
                dp[0] -= step;
            } else if (D_01B00B50 & 0x2000) {
                dp[0] += step;
            }
            if (D_01B00B50 & 0x20) {
                if (D_01B00B50 & 0x1000) {
                    dp[1] -= step;
                } else if (D_01B00B50 & 0x4000) {
                    dp[1] += step;
                }
            } else {
                if (D_01B00B50 & 0x1000) {
                    dp[2] += step;
                } else if (D_01B00B50 & 0x4000) {
                    dp[2] -= step;
                }
            }
            if (dp[0] != 0.0f || dp[1] != 0.0f || dp[2] != 0.0f) {
                if (D_01B00B56 != 0) {
                    dp[3] = 0.0f;
                    sceVu0InversMatrix(mtx, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(dp, mtx, dp);
                }
                if (pos != 0) {
                    pos[0] += dp[0];
                    pos[1] += dp[1];
                    pos[2] += dp[2];
                }
            }
        }
    }

    D_01B00B52 = ~D_01B00B50;
}
