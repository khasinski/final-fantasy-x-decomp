#include "p6_overlay.h"

/* F2 TU rank 7: Euler angle (0x10000 = full turn) to rotation matrix. Compiled with -O0. */

extern float D_004F4610[];   /* sine table, 4096 entries */

#define P6_SIN(a) D_004F4610[((a) & 0xFFFF) >> 4]
#define P6_COS(a) D_004F4610[((a) + 0x4000 & 0xFFFF) >> 4]

void func_01B09C30(float (*dst)[4], float (*a)[4], float (*b)[4]);

#define SHARED_FN func_01B088C8
#define SHARED_S1 func_01B09C30
#include "shared/func_01B088C8_09047.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void func_01B08B50(register float (*out)[4], register int *ang)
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
    func_01B09C30(m1, m1, m0);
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
    func_01B09C30(out, m0, m1);
}

void func_01B08DD8(register float (*out)[4], register int *ang)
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
    func_01B09C30(m1, m0, m1);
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
    func_01B09C30(out, m0, m1);
}

void func_01B09060(register float (*out)[4], register int *ang)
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
    func_01B09C30(m1, m1, m0);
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
    func_01B09C30(out, m0, m1);
}

void func_01B092E8(register float (*out)[4], register int *ang)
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
    func_01B09C30(m1, m0, m1);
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
    func_01B09C30(out, m0, m1);
}
void func_01B09AB0(EgoStdMatInit *a);

void func_01B09570(register EgoStdMatInit *a)
{
    EgoStdMat *obj = a->obj;

    func_01B09AB0(a);
    obj->n0 = a->n0;
    obj->n1 = a->n1;
    obj->n2 = a->n2;
    obj->u120.p.parent = a->parent;
    obj->order = 0;
}
