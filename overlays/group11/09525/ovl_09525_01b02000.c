#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "ovl_globals.h"
typedef unsigned int u128 __attribute__((mode(TI)));

extern u16 D_01B0056A;
extern char D_01B04668[];
extern char D_01B04678[];
extern char D_01B04688[];
extern char D_01B04698[];
extern char D_01B046B0[];
extern char D_01B046C8[];

extern int TkGetControlerHist(s32, s32, s32);

void effect_debug_pad_transform_ctrl(float *pos, s32 *ang, float *scl) {
    float d00[4];
    s32 d10[4];
    float d20[4];
    float mat[16];
    float spd;

    spd = 1.0f;
    D_01B00568 = TkGetControlerHist(1, 0, 0);
    D_01B0056A &= D_01B00568;
    D_01B0056C = D_01B0056A;
    if (D_01B0056C & 0x40) {
        D_01B0056E++;
        if (D_01B0056E >= 3) {
            D_01B0056E = 0;
        }
        if (D_01B0056E == 0) {
            func_002EF240(D_01B04668);
        } else if (D_01B0056E == 1) {
            func_002EF240(D_01B04678);
        } else if (D_01B0056E == 2) {
            func_002EF240(D_01B04688);
        }
    }

    if (D_01B0056C & 0x10) {
        if (pos != 0) {
            func_002EF240(D_01B04698, pos[0], pos[1], pos[2], pos[3]);
        }
        if (ang != 0) {
            func_002EF240(D_01B046B0, ang[0], ang[1], ang[2], ang[3]);
        }
        if (scl != 0) {
            func_002EF240(D_01B046C8, scl[0], scl[1], scl[2], scl[3]);
        }
    }

    if (D_01B00568 & 8) {
        spd *= 10.0f;
    }

    if (D_01B0056E < 2) {
        if (D_01B0056C & 4) {
            if (pos != 0) {
                pos[0] = pos[1] = pos[2] = 0.0f;
            }
            if (ang != 0) {
                ang[2] = 0;
                ang[1] = 0;
                ang[0] = 0;
            }
        }

        if (ang != 0 && (D_01B00568 & 0x80)) {
            *(u128 *)d10 = 0;
            if (D_01B00568 & 0x8000) {
                d10[1] = (s32)((float)d10[1] - (spd * 32768.0f) * 0.015625f);
            } else if (D_01B00568 & 0x2000) {
                d10[1] = (s32)((float)d10[1] + (spd * 32768.0f) * 0.015625f);
            }
            if (ang != 0) {
                ang[0] += d10[1];
            }

            *(u128 *)d20 = 0;
            if (D_01B00568 & 0x1000) {
                d20[1] -= spd * 0.001f;
            } else if (D_01B00568 & 0x4000) {
                d20[1] += spd * 0.001f;
            }
            if (scl != 0) {
                scl[0] += d20[1];
                scl[1] += d20[1];
                scl[2] += d20[1];
            }
        } else {
            *(u128 *)d00 = 0;
            if (D_01B00568 & 0x8000) {
                d00[0] -= spd * 10.0f;
            } else if (D_01B00568 & 0x2000) {
                d00[0] += spd * 10.0f;
            }
            if (D_01B00568 & 0x20) {
                if (D_01B00568 & 0x1000) {
                    d00[1] -= spd * 10.0f;
                } else if (D_01B00568 & 0x4000) {
                    d00[1] += spd * 10.0f;
                }
            } else {
                if (D_01B00568 & 0x1000) {
                    d00[2] += spd * 10.0f;
                } else if (D_01B00568 & 0x4000) {
                    d00[2] -= spd * 10.0f;
                }
            }
            if (d00[0] != 0.0f || d00[1] != 0.0f || d00[2] != 0.0f) {
                if (D_01B0056E != 0) {
                    *(s32 *)&d00[3] = 0;
                    sceVu0InversMatrix(mat, g_pppCameraMatrix);
                    sceVu0ApplyMatrix(d00, mat, d00);
                }
                if (pos != 0) {
                    pos[0] += d00[0];
                    pos[1] += d00[1];
                    pos[2] += d00[2];
                }
            }
        }
    }

    D_01B0056A = ~D_01B00568;
}
