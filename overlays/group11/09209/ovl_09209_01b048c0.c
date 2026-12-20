#include "common.h"

extern u8 *D_01B0BD58;
extern void func_01B0B788(void *, s32);

static inline void copy_vec128(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

void ovl_09209_01b048c0(void)
{
    u8 *base = D_01B0BD58;
    u8 *a = base + 0x390;
    u8 *p;

    *(float *)(a + 0x6C) = 0.13f;
    *(float *)(a + 0x68) = 0.13f;
    *(float *)(a + 0x64) = 0.13f;
    *(float *)(a + 0x60) = 0.13f;
    copy_vec128(base + 0x460, base + 0x9E0);
    *(float *)(a + 0xD4) -= 15.0f;
    *(float *)(a + 0xE8) = -5.0f;

    p = base + 0x5F00;
    p[0xF0] = 0x80;
    p[0xF1] = 0x80;
    p[0xF2] = 0x80;
    p[0xF3] = 0x30;
    *(u16 *)(p + 0x124) = 4;
    *(s32 *)(p + 0x120) = 0;
    *(s32 *)(p + 0x110) = 0;
    *(float *)(p + 0xF8) = 0.03f;
    *(float *)(p + 0xFC) = 0.03f;
    *(float *)(p + 0x100) = 0.03f;
    func_01B0B788(p, 0x75);
}
