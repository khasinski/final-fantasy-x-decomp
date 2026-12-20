#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0;
    float fD4;
    float fD8;
    float fDC;
} Ovl09476Obj;

extern u8 D_01B087A0[];

extern void func_01B04790(void *, void *, int, int, float, int, int);
extern Ovl09476Obj *func_01B08708(void);

void ovl_09476_16c8(Ovl09476Obj *s1)
{
    Ovl09476Obj *s0 = func_01B08708();

    if (s0 != 0) {
        float r = (func_002B3DF8(1.0f) + 0.5f) * 0.02f;
        func_01B04790(D_01B087A0, s0, 4, 0, r, 0, 0);
        {
            u_long128 *dst = (u_long128 *)&s0->fD0;
            u_long128 *src;
            src = (u_long128 *)&s1->fD0;
            __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
        }
        s0->fD4 -= 1.0f;
        s0->fC4 = s1->fC4;
    }
}
