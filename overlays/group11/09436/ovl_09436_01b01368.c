#include "vu0.h"

typedef struct {
    char pad00[0xF80];
    float vF80[4];
    float vF90[4];
    char padFA0[0x30];
    float vFD0[4];
    char padFE0[0x44C4];
    s32 i54A4;
    char pad54A8[8];
    s32 i54B0;
} Work1368;

extern Work1368 *D_01B09358;
extern void effect_target_get_opt_pos(s32, s32, float *);
extern float func_01B06420(float *, float *);

void ovl_09436_01b01368(void)
{
    Work1368 *s0 = D_01B09358;
    float *s2 = s0->vF80;
    float *s1 = s0->vF90;
    float *a1;
    s32 n;
    float inv;

    effect_target_get_opt_pos(s0->i54A4, 1, s1);
    s0->vF90[1] += 5.0f;
    n = (s32)(func_01B06420(s2, s1) * 0.5f);
    if (n <= 8) {
        n = 9;
    }
    if (n >= 16) {
        n = 15;
    }
    a1 = s0->vFD0;
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vsub.xyz $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%2)"
                     :
                     : "r"(s1), "r"(s2), "r"(a1)
                     : "memory");

    inv = 1.0f / (float)n;
    __asm__ volatile("mfc1 $3, %2\n"
                     "lqc2 $vf1, 0(%0)\n"
                     "qmtc2 $3, $vf2\n"
                     "vmulx.xyz $vf1, $vf1, $vf2x\n"
                     "sqc2 $vf1, 0(%1)"
                     :
                     : "r"(a1), "r"(a1), "f"(inv)
                     : "$3", "memory");

    s0->i54B0 = n;
    s0->vFD0[3] = 0.0f;
}
