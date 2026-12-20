#include "p8_types.h"
#include "p9_vm.h"
#include "common.h"

extern u8 *D_01B0A1E0;
extern u8 D_01B0A0B8[];

int func_01B066D8(void *a0, void *a1);
void func_01B06268(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B04B28(int a0, int a1, float f0);

#define SHARED_FN func_01B02A78
#define SHARED_S1 D_01B0A1E0
#define SHARED_S2 func_01B066D8
#define SHARED_S3 D_01B0A0B8
#include "shared/func_01B02C88_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void func_01B02B28(void)
{
    u8 *s1 = D_01B0A1E0;
    u8 *s0 = s1 + 0x130;
    float ang;

    func_01B06268(D_01B0A0B8, s0, 1, 0, 0, 0, 0.25f);
    {
        u8 *dst = s1 + 0x200;
        u8 *src = s1 + 0xA60;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
        *(float *)(s0 + 0xC4) = *(float *)(s1 + 0x3148);
        *(float *)(s0 + 0xD4) -= 200.0f;
        {
            u8 *dst2 = s1 + 0xA50;
            __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst2), "r"(dst) : "$7", "memory");
        }
    }
    *(float *)(s1 + 0xA54) -= 260.0f;
    func_01B04B28(-1, 1, 0.0f);
    ang = *(float *)(s1 + 0x3148) + 0.62831855f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(float *)(s1 + 0xA44) = ang;
    *(float *)(s1 + 0xA84) = 0.15707964f;
    *(float *)(s1 + 0xA94) = 0.0031415927f;
    *(int *)(s1 + 0x3154) = 1;
}
