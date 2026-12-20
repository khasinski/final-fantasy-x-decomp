#include "common.h"
#include "externs.h"


extern void func_01B0BB00(void *, void *);
extern void func_01B0B690(void *, void *, int, int, int, int, float);

void func_01B06AB0(void)
{
    u8 *s1 = D_01B102F0;

    func_01B0BB00(D_01B101A8, s1 + 0x980);
    func_01B0B690(D_01B101A8, s1, 0, 0, 0, 0, 0.009f);
    {
        float f = *(float *)(s1 + 0x1B08);
        u_long128 *dst = (u_long128 *)(s1 + 0xD0);
        u_long128 *src = (u_long128 *)(s1 + 0xCA0);
        *(float *)(s1 + 0xC4) = f;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
    }
    *(float *)(s1 + 0xE0) = 2.0f;
    *(float *)(s1 + 0xE8) = -11.5f;
    *(float *)(s1 + 0xD4) -= 0.5f;
}
