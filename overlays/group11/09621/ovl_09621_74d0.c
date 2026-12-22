#include "common.h"

#include "ovl_resident.h"
extern void func_00110C30(void *, s32, float);
extern void func_01B16B40(void *);
struct Chr;
extern void func_00108DA0(struct Chr *chr, s32 i, void *v);

extern void (*D_01B052F4)(void *, void *);
extern s32 D_01B00768[];
extern s32 D_01B00718[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx74D0;

void func_01B074D0(Ctx74D0 *a0) {
    float vec[4];
    float mat[16];
    void *tmp;
    u8 *s = a0->p04;

    switch (*(u32 *)(s + 0x20)) {
        case 0:
            *(s32 *)(s + 0x18) = (func_001ACEA0() % 20) + 40;
            (*(u32 *)(s + 0x20))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x18) <= 0) {
                *(float *)(s + 0x28) = 1.0f;
                (*(u32 *)(s + 0x20))++;
            }
            break;
        case 2:
            *(float *)(s + 0x28) -= 0.05f;
            if (*(float *)(s + 0x28) <= 0.0f) {
                *(float *)(s + 0x28) = 0.0f;
                *(u32 *)(s + 0x20) = 10000;
            }
            func_00110C30(*(void **)(*(u8 **)(s + 0x2C) + 0x58), D_01B00768[*(s32 *)(s + 0x1C)], *(float *)(s + 0x28));
            break;
        case 10000:
            tmp = a0->p00;
            func_01B16B40(&tmp);
            *(u32 *)(s + 0x20) = 20000;
            break;
    }

    *(float *)(s + 0xC4) += 0.2f;
    func_002DD068(vec, s + 0xC0, *(float *)(s + 0x24));
    func_002DD020(s + 0x70, s + 0x70, vec);
    *(s32 *)(s + 0xD0) += (s32)((float)*(s32 *)(s + 0xE0) * *(float *)(s + 0x24));
    *(s32 *)(s + 0xD4) += (s32)((float)*(s32 *)(s + 0xE4) * *(float *)(s + 0x24));
    *(s32 *)(s + 0xD8) += (s32)((float)*(s32 *)(s + 0xE8) * *(float *)(s + 0x24));
    if (*(float *)(s + 0x24) >= 0.3f) {
        *(float *)(s + 0x24) *= 0.95f;
    }
    D_01B052F4(mat, s + 0xD0);
    func_002DCE38(mat, s + 0x40, mat);
    func_002DCE38(s + 0x80, *(void **)(s + 0x30), mat);
    func_00108DA0(*(void **)(*(u8 **)(s + 0x2C) + 0x58), D_01B00718[*(s32 *)(s + 0x1C)], s + 0x80);
    (*(s32 *)(s + 0x18))--;
}
