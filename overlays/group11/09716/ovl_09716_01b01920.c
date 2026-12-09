#include "common.h"

typedef unsigned long u64;

typedef struct {
    char pad00[0x5B4];
    float f5B4;
    s32 i5B8;
    s32 i5BC;
    s32 i5C0;
    s32 i5C4;
} Work1920;

extern Work1920 *D_01B07ED0;
extern u8 *D_01B07ED4;
extern u8 D_01B0D630[];
extern void func_01B00AD0(void);
extern s32 func_01B020D8(s32);
extern u64 *op_oef2_a_get(void *, s32, s32);
extern void func_002DD128(float *);
extern void func_01B027E0(s32, float *);
extern void func_01B00CB0(s32, void *, float *, float *, u64, s32, float, float);
extern void func_01B00BB0(void);
extern void func_01B048D0(void *);

void ovl_09716_01b01920(void *a0)
{
    float m0[16];
    float m1[16];
    Work1920 *w = D_01B07ED0;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->i5B8 > 0) {
        w->i5B8--;
        alpha = ((w->i5BC - w->i5B8) * 80) / w->i5BC;
    } else {
        w->i5C0--;
        alpha = (w->i5C0 * 80) / w->i5C4;
    }

    f = w->f5B4 + 0.01f;
    w->f5B4 = f;
    if (f > 1.0f) {
        w->f5B4 = f - 1.0f;
    }

    func_01B00AD0();
    id = func_01B020D8(-1);
    tex = *op_oef2_a_get(D_01B0D630, 2, 7);
    func_002DD128(m1);
    func_01B027E0(-1, m0);
    func_01B00CB0(id, D_01B07ED4, m0, m1, tex, alpha, 0.0f, w->f5B4);
    func_01B00BB0();

    if (w->i5C0 <= 0) {
        func_01B048D0(a0);
    }
}
