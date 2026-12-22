#ifndef FFX_OP_ROT_C_H
#define FFX_OP_ROT_C_H

/* C versions of the handwritten rotation functions of op_2B4FF8.c, for compilers that do not target the EE.
 * Angles are in steps of 1/4096 turn. Each function computes dst = R * src, and dst may be src. */
#include "vu0.h"

extern float eff_sin_t[]; /* one turn in 4096 steps */

static inline void opRotate(void *dst, const void *src, float angle, int axis)
{
    u32 step = (u32)vu0m_ftoi(angle);

    vu0m_rotate(dst, src, axis, eff_sin_t[step & 0xFFF], eff_sin_t[(step + 0x400) & 0xFFF]);
}

void op_rot_m_x(Vec4 *dst, const Vec4 *src, float angle)
{
    opRotate(dst, src, angle, 0);
}

void op_rot_m_y(void *dst, void *src, float angle)
{
    opRotate(dst, src, angle, 1);
}

void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle)
{
    opRotate(dst, src, angle, 2);
}

/* Rotates about the axes first, second, third (in this order) by angles[axis] */
static inline void opRotateAll(void *dst, const void *src, const float *angles, int first, int second, int third)
{
    opRotate(dst, src, angles[first], first);
    opRotate(dst, dst, angles[second], second);
    opRotate(dst, dst, angles[third], third);
}

/* The same, then adds the xyz of the translation to the last row */
static inline void opRotateTranslate(void *dst, const void *src, const float *angles, const void *translation, int first,
                                     int second, int third)
{
    Vu0Vec offset = vu0m_load(translation); /* read first, it may be part of dst */
    Vec4 *row = dst;

    opRotateAll(dst, src, angles, first, second, third);
    vu0m_store(&row[3], vu0m_addv(vu0m_load(&row[3]), offset, 3));
}

void op_rot_m(void *dst, void *src, void *angles)
{
    opRotateAll(dst, src, angles, 2, 1, 0);
}

/* The names of the variants do not follow the order in which the axes are applied. */
void op_rt_m(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 2, 1, 0);
}

void op_rt_m_xyz(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 2, 0, 1);
}

void op_rt_m_xzy(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 1, 2, 0);
}

void op_rt_m_yxz(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 1, 0, 2);
}

void op_rt_m_yzx(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 0, 2, 1);
}

void op_rt_m_zxy(void *dst, void *src, void *angles, void *translation)
{
    opRotateTranslate(dst, src, angles, translation, 0, 1, 2);
}

#endif
