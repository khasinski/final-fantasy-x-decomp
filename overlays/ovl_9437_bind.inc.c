#include "common.h"

typedef struct {
    u8 pad00[0x1F18];
    int w1F18;
    int w1F1C;
} ObjA310;

typedef struct {
    u32 pad00;
    int cnt;
    u8 pad08[0xD];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    void *pC4;
    void *pC8;
} ObjAE0;

extern ObjAE0 D_01B00AE0;
extern ObjA310 *D_01B0A310;

extern void *OVL_9437_GET_ELEM(int);
extern void Ch_EnClip(void *, int);
extern void Ch_BindToElem(void *, void *, int);

void OVL_9437_FUNC(void)
{
    ObjA310 *s3 = D_01B0A310;
    ObjAE0 *s1 = &D_01B00AE0;
    void *s2 = 0;
    void *s0;

    if (s3->w1F1C != -1) {
        s0 = OVL_9437_GET_ELEM(s3->w1F1C);
        s1->b16 = 0x21;
        s1->pC8 = s0;
        Ch_EnClip(s0, 0);
        s2 = s0;
        s1->cnt++;
    }
    s0 = OVL_9437_GET_ELEM(0x4029);
    s1->b15 = 0x20;
    s1->pC4 = s0;
    Ch_EnClip(s0, 0);
    {
        register int c __asm__("$3") = s1->cnt + 1; /* DEBT(REG): pin to match ee-gcc allocation */
        s1->cnt = c;
    }
    if (s2 != 0) {
        Ch_BindToElem(s0, s2, (s3->w1F18 == 6) ? 4 : OVL_9437_ALT_BONE);
    }
}
