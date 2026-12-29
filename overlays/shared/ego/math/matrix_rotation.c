#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 7: Euler angle (0x10000 = full turn) to rotation matrix. Compiled with -O0. */

extern float eff_sin_t[];   /* sine table, 4096 entries */

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void ego_mtx_mul(float (*dst)[4], float (*a)[4], float (*b)[4]);

#define SHARED_FN ego_mtx_rot_xyz
#define SHARED_S1 ego_mtx_mul
#include "rotation_xyz.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void ego_mtx_rot_yxz(register float (*out)[4], register int *ang)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = P6_SIN(ang[2]);
    c = P6_COS(ang[2]);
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
    s = P6_SIN(ang[0]);
    c = P6_COS(ang[0]);
    m1[0][0] = 1.0f;
    m1[0][1] = 0.0f;
    m1[0][2] = 0.0f;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = c;
    m1[1][2] = s;
    m1[1][3] = 0.0f;
    m1[2][0] = 0.0f;
    m1[2][1] = -s;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;
    ego_mtx_mul(m1, m1, m0);
    s = P6_SIN(ang[1]);
    c = P6_COS(ang[1]);
    m0[0][0] = c;
    m0[0][1] = 0.0f;
    m0[0][2] = -s;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = 1.0f;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = s;
    m0[2][1] = 0.0f;
    m0[2][2] = c;
    m0[2][3] = 0.0f;
    ego_mtx_mul(out, m0, m1);
}

void ego_mtx_rot_yzx(register float (*out)[4], register int *ang)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = P6_SIN(ang[2]);
    c = P6_COS(ang[2]);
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
    s = P6_SIN(ang[0]);
    c = P6_COS(ang[0]);
    m1[0][0] = 1.0f;
    m1[0][1] = 0.0f;
    m1[0][2] = 0.0f;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = c;
    m1[1][2] = s;
    m1[1][3] = 0.0f;
    m1[2][0] = 0.0f;
    m1[2][1] = -s;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;
    ego_mtx_mul(m1, m0, m1);
    s = P6_SIN(ang[1]);
    c = P6_COS(ang[1]);
    m0[0][0] = c;
    m0[0][1] = 0.0f;
    m0[0][2] = -s;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = 1.0f;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = s;
    m0[2][1] = 0.0f;
    m0[2][2] = c;
    m0[2][3] = 0.0f;
    ego_mtx_mul(out, m0, m1);
}

void ego_mtx_rot_zyx(register float (*out)[4], register int *ang)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = P6_SIN(ang[0]);
    c = P6_COS(ang[0]);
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
    s = P6_SIN(ang[1]);
    c = P6_COS(ang[1]);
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
    ego_mtx_mul(m1, m1, m0);
    s = P6_SIN(ang[2]);
    c = P6_COS(ang[2]);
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
    ego_mtx_mul(out, m0, m1);
}

void ego_mtx_rot_xzy(register float (*out)[4], register int *ang)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = P6_SIN(ang[1]);
    c = P6_COS(ang[1]);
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
    s = P6_SIN(ang[2]);
    c = P6_COS(ang[2]);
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
    ego_mtx_mul(m1, m0, m1);
    s = P6_SIN(ang[0]);
    c = P6_COS(ang[0]);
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
    ego_mtx_mul(out, m0, m1);
}
void EgoMat_init_base(EgoStdMatInit *a);

void EgoStdMat_init_base(register EgoStdMatInit *a)
{
    EgoStdMat *obj = a->obj;

    EgoMat_init_base(a);
    obj->positionNode = a->positionNode;
    obj->rotationNode = a->rotationNode;
    obj->scaleNode = a->scaleNode;
    obj->parent = a->parent;
    obj->order = 0;
}
