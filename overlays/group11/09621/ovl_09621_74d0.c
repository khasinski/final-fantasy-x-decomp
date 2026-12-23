#include "common.h"

#include "ovl_resident.h"
extern void Ch_ModelSetAlpha(void *, s32, float);
extern void EgoListItm_unlink(void *);
struct Chr;
extern void Ch_ElemSetReplaceMatrix(struct Chr *chr, s32 i, void *v);

extern void (*D_01B052F4)(void *, void *);
extern s32 D_01B00768[];
extern s32 D_01B00718[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx74D0;

void jecht_shot_debris_piece_task(Ctx74D0 *a0) {
    float vec[4];
    float mat[16];
    void *tmp;
    u8 *s = a0->p04;

    switch (*(u32 *)(s + 0x20)) {
        case 0:
            *(s32 *)(s + 0x18) = (MsRnd() % 20) + 40;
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
            Ch_ModelSetAlpha(*(void **)(*(u8 **)(s + 0x2C) + 0x58), D_01B00768[*(s32 *)(s + 0x1C)], *(float *)(s + 0x28));
            break;
        case 10000:
            tmp = a0->p00;
            EgoListItm_unlink(&tmp);
            *(u32 *)(s + 0x20) = 20000;
            break;
    }

    *(float *)(s + 0xC4) += 0.2f;
    sceVu0ScaleVector(vec, s + 0xC0, *(float *)(s + 0x24));
    sceVu0AddVector(s + 0x70, s + 0x70, vec);
    *(s32 *)(s + 0xD0) += (s32)((float)*(s32 *)(s + 0xE0) * *(float *)(s + 0x24));
    *(s32 *)(s + 0xD4) += (s32)((float)*(s32 *)(s + 0xE4) * *(float *)(s + 0x24));
    *(s32 *)(s + 0xD8) += (s32)((float)*(s32 *)(s + 0xE8) * *(float *)(s + 0x24));
    if (*(float *)(s + 0x24) >= 0.3f) {
        *(float *)(s + 0x24) *= 0.95f;
    }
    D_01B052F4(mat, s + 0xD0);
    sceVu0MulMatrix(mat, s + 0x40, mat);
    sceVu0MulMatrix(s + 0x80, *(void **)(s + 0x30), mat);
    Ch_ElemSetReplaceMatrix(*(void **)(*(u8 **)(s + 0x2C) + 0x58), D_01B00718[*(s32 *)(s + 0x1C)], s + 0x80);
    (*(s32 *)(s + 0x18))--;
}
