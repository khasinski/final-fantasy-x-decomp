#include "common.h"
#include "ovl_resident.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

extern u8 *D_01B0A480;
extern s32 D_01B0A414;
extern s32 D_01B0A434;
extern s32 D_01B0A454;
extern s32 D_01B0A474;

extern void func_01B037B0(s32, float *, s32);
extern float func_01B03688(s32);
extern void func_01B04A20(s32, void *);
extern void func_01B04FA0(s32, void *, void *);
extern void func_01B04518(s32, s32);
extern void func_01B04478(s32, s32);

void func_01B01F98(void) {
    float v0[4];
    float v1[4];
    int ofs;
    u8 *s;
    float *v1_p;

    s = D_01B0A480;
    func_01B037B0(0, v0, 0);
    copy_vec(s + 0xCD0, v0);
    v1[0] = 0.0f;
    v1[1] = func_01B03688(0);
    {
        u8 *pc50 = s + 0xC50;
        v1[2] = 0.0f;
        v1_p = v1;
        v1[3] = 0.0f;
        copy_vec(pc50, v1_p);
    }
    copy_vec(s + 0xC60, v0);
    func_01B04A20(0, s + 0xAD0);
    func_01B04FA0(0, s + 0xAD0, v1_p);
    copy_vec(s + 0xB00, s + 0xC60);

    copy_vec(s + 0xC70, v1_p);
    copy_vec(s + 0xC80, v0);
    ofs = 0xB10;
    func_01B04A20(-1, s + ofs);
    func_01B04FA0(-1, s + ofs, v1_p);
    copy_vec(s + 0xB40, s + 0xC80);

    func_01B04518(-1, 1);
    func_01B04478(-1, 0);
    func_0029A878();

    *(s32 *)(s + 0xEDC) = 0;
    *(float *)(s + 0xEC8) = v1[1];
    *(float *)(s + 0xEC4) = 0.0f;
    {
        s32 one = 1;
        D_01B0A414 = one;
        D_01B0A434 = one;
        D_01B0A454 = one;
        *(float *)(s + 0xEC0) = 0.0f;
        D_01B0A474 = one;
    }
}
