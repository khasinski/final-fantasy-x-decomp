#include "common.h"

typedef struct {
    u8 pad00[0xB90];
    u8 fB90[0xE0];
    u_long128 vC70;
    u_long128 vC80;
    u8 padC90[0x20];
    u_long128 vCB0;
    float fCC0;
    float fCC4;
    float fCC8;
    float fCCC;
} Ovl09644Work_17b0;

extern Ovl09644Work_17b0 *D_01B08A90;

extern void func_01B02B38(int, int);
extern void func_01B03070(int, void *);
extern void func_01B035F0(int, void *, void *);

void ovl_09644_17b0(void)
{
    Ovl09644Work_17b0 *s0 = D_01B08A90;
    void *s1 = s0->fB90;
    u_long128 *pCB0;

    func_01B03070(2, s1);
    pCB0 = &s0->vCB0;
    {
        u_long128 *src = &s0->vC70;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(pCB0), "r"(src) : "$7", "memory");
    }
    {
        u_long128 *dst = (u_long128 *)&s0->fCC0;
        u_long128 *src = &s0->vC80;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
    }
    func_01B035F0(2, s1, pCB0);
    s0->fCC4 -= 5.0f;
    func_01B02B38(2, 0);
}
