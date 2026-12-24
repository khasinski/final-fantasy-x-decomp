#ifndef FFX_OP_VECTOR_C_H
#define FFX_OP_VECTOR_C_H

/* C version of the vector commands of the two script languages (opu_v*, opp_anmm_v*), for compilers that do not target
 * the EE. A command has one s16 operand for each component that is selected in the thread flags, x = 0x1000,
 * y = 0x2000, z = 0x4000, w = 0x8000. The operands are packed: the first one belongs to the first selected component. */
#include "vu0.h"

#define OP_VECTOR_SELECTED(flags, axis) ((flags) & 0x1000 << (axis))

/* Fixed-point factors of the commands, one quadword of equal words per command. 0x1000 is 1.0. */
extern s32 g_OpVectorOperandScaleTable[6][4];

/* operand[i] * scale / 4096. The asm multiplies the low halfwords (pmulth). */
static inline float opVectorOperand(const s16 *operand, int i, s32 scale)
{
    return (float)(operand[i] * (s16)scale) / 4096.0f;
}

/* v[axis] = operand, or v[axis] += operand * random[i] with a random factor per operand (random may be 0). Returns the
 * number of operands. */
static inline int opVectorSet(float *v, const s16 *operand, s32 scale, int flags, int axes)
{
    int axis;
    int n = 0;

    for (axis = 0; axis < axes; axis++) {
        if (OP_VECTOR_SELECTED(flags, axis)) {
            v[axis] = opVectorOperand(operand, n++, scale);
        }
    }
    return n;
}

static inline int opVectorAdd(float *v, const s16 *operand, s32 scale, int flags, int axes, const float *random)
{
    int axis;
    int n = 0;

    for (axis = 0; axis < axes; axis++) {
        if (OP_VECTOR_SELECTED(flags, axis)) {
            float value = opVectorOperand(operand, n, scale);

            v[axis] += random != 0 ? value * random[n] : value;
            n++;
        }
    }
    return n;
}

/* The next three random numbers, -1..1 */
static inline void opVectorRandom3(float *random)
{
    int i;

    for (i = 0; i < 3; i++) {
        random[i] = vu0m_rand_reseed() * 2.0f - 3.0f;
    }
}

#endif
