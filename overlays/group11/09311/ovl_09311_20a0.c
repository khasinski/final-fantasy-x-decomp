#include "vu0.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    sceVu0FMATRIX m;
    float f40[4];
    Vec4 pos;
} Ovl65C0_09311;

extern Ovl65C0_09311 D_01B065C0;
extern float D_01B06714;
extern float D_01B06718;

extern void func_01B00C48(void *, void *, void *, int, int);
extern void func_01B02308(void);
extern void effect_copy_screen_camera_mtx(void *, void *);

static __inline__ void wrap_angle(float *p, float d)
{
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void ovl_09311_20a0(void *arg0, void *arg1)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX m2;
    sceVu0FMATRIX m3;
    void *p_m2;
    void *res;

    if (D_01B06710 <= 0.0f) {
        return;
    }
    D_01B0671C += 1;
    if (D_01B0671C > 128) {
        D_01B0671C = 128;
    }
    {
        Ovl65C0_09311 *s0 = &D_01B065C0;
        sceVu0UnitMatrix(m0);
        m0[2][2] = D_01B06710;
        m0[1][1] = D_01B06710;
        m0[0][0] = D_01B06710;
        {
            u_long128 *dst = (u_long128 *)m0[3];
            u_long128 *src = (u_long128 *)&s0->pos;
            MMI_COPY_VEC_A3(dst, src);
        }
    }
    p_m2 = m2;
    m0[3][1] += D_01B06710 * (40.0f / 0.085f);
    effect_copy_screen_camera_mtx(m1, p_m2);
    wrap_angle(&D_01B06714, 3.1415927f / 50.0f);
    wrap_angle(&D_01B06718, 3.1415927f / 40.0f);
    sceVu0UnitMatrix(m3);
    sceVu0MulMatrix(m3, p_m2, m3);
    sceVu0RotMatrixX(m3, m3, D_01B06714);
    sceVu0RotMatrixY(m3, m3, D_01B06718);
    m3[3][0] = 0.0f;
    m3[3][1] = 0.0f;
    m3[3][2] = 0.0f;
    res = op_oef2_a_get(&D_01B0BD20, 4, 0);
    func_01B00C48(res, m0, m3, D_01B0671C, 1);
    func_01B00C48(res, m0, m3, D_01B0671C / 2, 0);
    func_01B02308();
}
