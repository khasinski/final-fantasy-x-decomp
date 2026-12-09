#include "common.h"
#include "vu0.h"

extern u8 *D_01B0A068;
extern u8 D_01B0FCB0[];
extern void func_01B03EF8(s32, float (*)[4]);
extern void func_002DCE38(float (*)[4], float (*)[4], float (*)[4]);
extern void func_002DCE08(void *, float (*)[4], float *);
extern void func_01B05C58(void *, s32, s32);

typedef struct {
    u8 pad[0x20];
    float (*matrix)[4];
    float *points[3];
} Attachment;

void func_01B03110(u8 *actor) {
    float base[4][4], transform[4][4], center[4];
    Attachment *item = (Attachment *)(D_01B0A068 + (0xCD0 + 0x30 * *(s32 *)(actor + 0x120)));
    func_01B03EF8(0, base);
    func_002DCE38(transform, base, item->matrix);
    /* DEBT(ORDER): Require center at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : : "r"(center) : "memory");
    {
        /* DEBT(REG): Keep a in $4 for the VU0_LQC2 operands. */
        register float *a __asm__("$4") = item->points[0];
        /* DEBT(REG): Keep b in $2 for the assignment from item->points[1]. */
        register float *b __asm__("$2");
        /* DEBT(ORDER): Keep a live across this point. The memory clobber also constrains loads and stores. */
        __asm__ volatile("" : "+r"(a) : : "memory");
        b = item->points[1];
        VU0_LQC2(1, 0, a);
        VU0_LQC2(2, 0, b);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, center);
    }
    {
        /* DEBT(REG): Keep c in $3 for the VU0_LQC2 operands. */
        register float *c __asm__("$3") = item->points[2];
        VU0_LQC2(1, 0, center);
        VU0_LQC2(2, 0, c);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, center);
    }
    {
        float count = 3.0f;
        s32 bits;
        /* DEBT(FAKE): Handwritten template uses mfc1 to control the emitted instructions. */
        __asm__ volatile ("mfc1 %0, %1" : "=r"(bits) : "f"(count));
        VU0_LQC2(1, 0, center);
        VU0_QMTC2(2, bits);
        VU0_OP("vdiv Q, $vf0w, $vf2x");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf1, $vf1, Q");
        VU0_SQC2(1, 0, center);
    }
    func_002DCE08(actor + 0xD0, transform, center);
    *(float *)(actor + 0xDC) = 1.0f;
    func_01B05C58(D_01B0FCB0, 0, 1);
    *(s32 *)(actor + 0x104) = 0;
}
