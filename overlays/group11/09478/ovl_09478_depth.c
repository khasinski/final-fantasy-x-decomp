#include "vu0.h"

#include "ovl_resident.h"
extern u8 *D_01B102F0;
extern struct { int unused; int count; } D_01B00EE8;

extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(float *, void *, float *);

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
    int i;
    displacement[2] = -100000.0f;
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixY(matrix, matrix, -*(float *)(state + 0x1B08));
    for (i = 1; i < D_01B00EE8.count; i++) {
        effect_target_get_pos(i, world, 0);
        DIFFERENCE(relative, world, state + 0xCA0);
        relative[3] = 1.0f;
        sceVu0ApplyMatrix(relative, matrix, relative);
        relative[2] += effect_target_get_width(i);
        if (relative[2] > displacement[2]) {
            displacement[2] = relative[2];
        }
    }

    rotation[0] = 0.0f;
    rotation[1] = *(float *)(state + 0x1B08);
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    displacement[0] = 0.0f;
    displacement[1] = 0.0f;
    displacement[2] += 20.0f;
    displacement[3] = 1.0f;
    MMI_COPY_VEC_A3_SRC_FIRST(state + 0xCB0, state + 0xCA0);
    vec3_add_rotated_offset(rotation, (float *)(state + 0xCB0), displacement);
    displacement[2] = 100.0f;
    MMI_COPY_VEC_A3_SRC_FIRST(state + 0xC70, state + 0xCB0);
    vec3_add_rotated_offset(rotation, (float *)(state + 0xC70), displacement);
    MMI_COPY_VEC_A3_SRC_FIRST(state + 0xC90, state + 0xC70);
}
