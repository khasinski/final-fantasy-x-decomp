#include "common.h"

typedef unsigned long u64;

typedef struct {
    char pad00[0xEA0];
    float fEA0;
    s32 iEA4;
    s32 iEA8;
    s32 iEAC;
    s32 iEB0;
} Work1928;

extern Work1928 *D_01B097A8;
extern u8 *D_01B097AC;
extern u8 D_01B0F2B0[];
extern void func_01B04CB8(void *);
extern void func_01B00C88(void);
extern s32 func_01B024C0(s32);
extern u64 *op_oef2_a_get(void *, s32, s32);
extern void func_002DD128(float *);
extern void func_01B02BC8(s32, float *);
extern void func_01B00E58(s32, void *, float *, float *, u64, float, s32, float);
extern void func_01B00D68(void);

void ovl_09394_01b01928(void *a0)
{
    float m0[16];
    float m1[16];
    Work1928 *w = D_01B097A8;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->iEAC <= 0) {
        func_01B04CB8(a0);
        return;
    }

    if (w->iEA4 > 0) {
        w->iEA4--;
        alpha = ((w->iEA8 - w->iEA4) * 80) / w->iEA8;
    } else {
        w->iEAC--;
        alpha = (w->iEAC * 80) / w->iEB0;
    }

    f = w->fEA0 - 0.015f;
    w->fEA0 = f;
    if (f < 0.0f) {
        w->fEA0 = f + 1.0f;
    }

    func_01B00C88();
    id = func_01B024C0(-1);
    tex = *op_oef2_a_get(D_01B0F2B0, 2, 6);
    func_002DD128(m1);
    func_01B02BC8(-1, m0);
    func_01B00E58(id, D_01B097AC, m0, m1, tex, 0.0f, alpha, w->fEA0);
    func_01B00D68();
}
