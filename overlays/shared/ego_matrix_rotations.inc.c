#include "common.h"
#include "ego_mtx_mul.h"

extern float eff_sin_t[];

/* m = m * rhs; returns m. */
static inline void *ego_mtx_mul_in_place(void *m, void *rhs)
{
    ego_mtx_mul(m, m, rhs);
    return m;
}

void ego_mtx_rot_xyz(register void *dst, register s32 *rot)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = eff_sin_t[(s32)(rot[2] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[2] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = s;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = -s;
    m0[1][1] = c;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = 0.0f;
    m0[2][2] = 1.0f;
    m0[2][3] = 0.0f;
    m0[3][0] = 0.0f;
    m0[3][1] = 0.0f;
    m0[3][2] = 0.0f;
    m0[3][3] = 1.0f;

    s = eff_sin_t[(s32)(rot[1] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[1] + 0x4000) & 0xFFFF) >> 4];

    m1[0][0] = c;
    m1[0][1] = 0.0f;
    m1[0][2] = -s;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = 1.0f;
    m1[1][2] = 0.0f;
    m1[1][3] = 0.0f;
    m1[2][0] = s;
    m1[2][1] = 0.0f;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;

#ifdef FFX_TARGET_JP
    ego_mtx_mul(m1, m1, m0);
#else
    ego_mtx_mul_in_place(m1, m0);
#endif

    s = eff_sin_t[(s32)(rot[0] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[0] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = 1.0f;
    m0[0][1] = 0.0f;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = c;
    m0[1][2] = s;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = -s;
    m0[2][2] = c;
    m0[2][3] = 0.0f;

    ego_mtx_mul(dst, m0, m1);
}

void ego_mtx_rot_zyx(register void *dst, register s32 *rot)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = eff_sin_t[(s32)(rot[0] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[0] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = 1.0f;
    m0[0][1] = 0.0f;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = c;
    m0[1][2] = s;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = -s;
    m0[2][2] = c;
    m0[2][3] = 0.0f;
    m0[3][0] = 0.0f;
    m0[3][1] = 0.0f;
    m0[3][2] = 0.0f;
    m0[3][3] = 1.0f;

    s = eff_sin_t[(s32)(rot[1] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[1] + 0x4000) & 0xFFFF) >> 4];

    m1[0][0] = c;
    m1[0][1] = 0.0f;
    m1[0][2] = -s;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = 1.0f;
    m1[1][2] = 0.0f;
    m1[1][3] = 0.0f;
    m1[2][0] = s;
    m1[2][1] = 0.0f;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;

#ifdef FFX_TARGET_JP
    ego_mtx_mul(m1, m1, m0);
#else
    ego_mtx_mul_in_place(m1, m0);
#endif

    s = eff_sin_t[(s32)(rot[2] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[2] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = s;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = -s;
    m0[1][1] = c;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = 0.0f;
    m0[2][2] = 1.0f;
    m0[2][3] = 0.0f;

    ego_mtx_mul(dst, m0, m1);
}
