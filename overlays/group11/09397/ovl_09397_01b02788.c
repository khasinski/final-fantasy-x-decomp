#include "common.h"

typedef unsigned long u64;

typedef struct {
    char pad00[0x1448];
    float f1448;
    s32 i144C;
    s32 i1450;
    s32 i1454;
    s32 i1458;
} Work2788;

extern Work2788 *D_01B09E00;
extern u8 *D_01B09E04;
extern u8 D_01B0F490[];
extern void func_01B00CB0(void);
extern s32 func_01B03518(s32);
extern u64 *op_oef2_a_get(void *, s32, s32);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_01B03C20(s32, float *);
extern void func_01B00E90(s32, void *, float *, float *, u64, float, float, s32);
extern void func_01B00D90(void);
extern void func_01B05D10(void *);

void ovl_09397_01b02788(void *a0)
{
    float m0[16];
    float m1[16];
    Work2788 *w = D_01B09E00;
    s32 alpha;
    s32 id;
    u64 tex;
    float f;

    if (w->i144C > 0) {
        w->i144C--;
        alpha = ((w->i1450 - w->i144C) * 80) / w->i1450;
    } else {
        w->i1454--;
        alpha = (w->i1454 * 80) / w->i1458;
    }

    f = w->f1448 - 0.015f;
    w->f1448 = f;
    if (f < 0.0f) {
        w->f1448 = f + 1.0f;
    }

    func_01B00CB0();
    id = func_01B03518(-1);
    tex = *op_oef2_a_get(D_01B0F490, 2, 12);
    func_002DD128(m1);
    func_002DD318(m1, m1, 1.5707964f);
    func_01B03C20(-1, m0);
    func_01B00E90(id, D_01B09E04, m0, m1, tex, w->f1448, 0.0f, alpha);
    func_01B00D90();

    if (w->i1454 <= 0) {
        func_01B05D10(a0);
    }
}
