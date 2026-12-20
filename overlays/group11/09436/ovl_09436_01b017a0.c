#include "p8_motion.h"
#include "p9_vm.h"
#include "vu0.h"

typedef struct {
    char pad00[0xC4];
    float fC4;
    char padC8[0x8];
    float vD0[4];
    char padE0[4];
    float fE4;
    float fE8;
} Sub17A0;

typedef struct {
    char pad00[0x720];
    Sub17A0 sub;
    char pad80C[0x754];
    float vF60[4];
    char padF70[0x20];
    float vF90[4];
    char padFA0[0x30];
    float vFD0[4];
    char padFE0[0x44C0];
    float f54A0;
    s32 i54A4;
    char pad54A8[8];
    s32 i54B0;
} Work17A0;

extern Work17A0 *D_01B09358;
extern P8Motion D_01B09338;
extern const P8MotCmd D_01B008A0[];
extern u8 D_01B09290[];
extern void func_01B04610(int, P8Motion *, const P8MotCmd *);
extern void func_01B05548(void *, void *, s32, s32, s32, s32, float);
extern void func_01B03FB8(s32, s32);

void ovl_09436_01b017a0(P9Vm *a0)
{
    Work17A0 *s1 = D_01B09358;
    float *s2;

    if (s1->i54B0 > 0) {
        s1->i54B0--;
    }
    s2 = s1->vF60;
    {
        float *pfd0 = s1->vFD0;
        /* DEBT(ORDER): Compute the vector address before the transform setup. */
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1, $vf1, $vf2\n"
                         "sqc2     $vf1, 0(%0)"
                         :
                         : "r"(s2), "r"(pfd0)
                         : "memory");
    }

    if (s1->i54B0 == 8) {
        func_01B04610(-1, &D_01B09338, D_01B008A0);
    }
    if (s1->i54B0 == 1) {
        Sub17A0 *s0 = &s1->sub;
        func_01B05548(D_01B09290, s0, 6, 0, 0, 0, 0.25f);
        MMI_COPY_VEC_A3(s0->vD0, s1->vF90);
        s0->fC4 = s1->f54A0;
        s0->fE4 = -4.0f;
        s0->fE8 = -6.0f;
        func_01B03FB8(s1->i54A4, 13);
    }
    if (s1->i54B0 <= 0) {
        MMI_COPY_VEC_A3(s2, s1->vF90);
        a0->state = P9_RUNNING;
    }
}
