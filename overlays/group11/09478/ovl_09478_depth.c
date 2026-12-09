#include "vu0.h"

extern u8 *D_01B102F0;
extern struct { int unused; int count; } D_01B00EE8;

extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_01B08D70(int, float *, int);
extern void func_002DCE08(float *, void *, float *);
extern float func_01B090E0(int);
extern void func_01B0C4C8(float *, void *, float *);

/* Difference of world positions, preserving the first input's fourth lane. */
#define DIFFERENCE(dst, left, right) \
    __asm__ volatile ("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\t" \
        "vsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" \
        : : "r"(dst), "r"(left), "r"(right) : "memory")

void func_01B08448(void)
{
    float matrix[4][4];
    float relative[4], world[4], rotation[4], displacement[4];
    u8 *state = D_01B102F0;
    /* DEBT(REG): Keep center in $20 for the assignment from (u_long128 *)(state + 0xCA0). */
    register u_long128 *center __asm__("$20");
    /* DEBT(REG): Keep near in $22 for the assignment from (u_long128 *)(state + 0xCB0). */
    register u_long128 *near __asm__("$22");
    /* DEBT(REG): Keep far in $21 for the assignment from (u_long128 *)(state + 0xC70). */
    register u_long128 *far __asm__("$21");
    u_long128 *saved;
    int i;
    displacement[2] = -100000.0f;
    func_002DD128(matrix);
    func_002DD318(matrix, matrix, -*(float *)(state + 0x1B08));
    for (i = 1; i < D_01B00EE8.count; i++) {
        func_01B08D70(i, world, 0);
        DIFFERENCE(relative, world, state + 0xCA0);
        relative[3] = 1.0f;
        func_002DCE08(relative, matrix, relative);
        relative[2] += func_01B090E0(i);
        if (relative[2] > displacement[2]) {
            displacement[2] = relative[2];
        }
    }

    {
        float depth = 20.0f + displacement[2];
        rotation[0] = 0.0f;
        rotation[1] = *(float *)(state + 0x1B08);
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        displacement[0] = 0.0f;
        displacement[1] = 0.0f;
        displacement[3] = 1.0f;
        /* DEBT(ORDER): Keep depth live across this point. */
        __asm__("" : "+f"(depth));
        displacement[2] = depth;
    }
    center = (u_long128 *)(state + 0xCA0);
    near = (u_long128 *)(state + 0xCB0);
    MMI_ASM_LQ(7, 0, center);
    MMI_ASM_SQ(7, 0, near);
    func_01B0C4C8(rotation, near, displacement);
    displacement[2] = 100.0f;
    far = (u_long128 *)(state + 0xC70);
    MMI_ASM_LQ(7, 0, near);
    MMI_ASM_SQ(7, 0, far);
    func_01B0C4C8(rotation, far, displacement);
    saved = (u_long128 *)(state + 0xC90);
    MMI_ASM_LQ(7, 0, far);
    MMI_ASM_SQ(7, 0, saved);
}
