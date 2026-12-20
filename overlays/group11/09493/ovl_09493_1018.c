#include "p8_types.h"
#include "common.h"
#include "externs.h"

static __inline__ void copyVec128(void *dst, const void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

typedef struct {
    u8 pad00[0x980];
    P8PObj sub;
    u8 padAB0[0x260];
    u8 fD10[0x30];
    u_long128 vD40;
    u8 padD50[0x200];
    float fF50[4];
    u_long128 vF60;
    u_long128 vF70;
    u8 padF80[0x46D0];
    u8 f5650[0xC0];
    float f5710;
} Ovl09493Work_1018;

extern u8 D_01B00748[];
extern Ovl09493Work_1018 *D_01B08E28;

extern void func_01B03968(int, void *);
extern int func_01B05018(void *, void *, int, int, float, int, int);

void ovl_09493_1018(void)
{
    Ovl09493Work_1018 *s0 = D_01B08E28;
    P8PObj *s1 = &s0->sub;
    u_long128 *src;

    func_01B05018(D_01B08D60, s1, 8, 0, 0.15f, 0, 0);
    src = &s0->vF70;
    {
        u_long128 *dst = &s1->trans.q;
        copyVec128(dst, src);
    }
    {
        float y = s1->trans.v.y - 2.0f;
        s1->rot.v.y = s0->f5710;
        s1->trans.v.y = y;
    }
    func_01B047A0(s0->f5650, D_01B0F3A0, D_01B00748);
    s1->attachment = s0->f5650;
    s0->fF50[0] = 0.0f;
    s0->fF50[2] = 0.0f;
    s0->fF50[3] = 0.0f;
    s0->fF50[1] = s0->f5710;
    func_01B03EE8(-1, s0->fD10, s0->fF50);
    {
        u_long128 *dst = &s0->vD40;
        copyVec128(dst, src);
    }
    {
        u_long128 *dst = &s0->vF60;
        copyVec128(dst, src);
    }
    func_01B03968(-1, s0->fD10);
}
