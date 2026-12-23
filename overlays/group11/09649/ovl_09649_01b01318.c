#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    char pad00[0x1474];
    float ang;
    char pad1478[8];
    float v1480[4];
    char pad1490[0x80];
    float v1510[4];
    float v1520[4];
} Work1318;

extern Work1318 *D_01B0B1F8;
extern void *D_01B0B1FC;
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void sceVu0RotMatrix(float *, float *, float *);

void hellfire_init_ground_slab_bounds(void)
{
    float m0[4][4];
    float m1[4][4];
    float v0[4];
    float rot[4];
    float off[4];
    float pmin[4];
    float pmax[4];
    Work1318 *s3;
    float a;
    s32 bits;

    off[0] = 23.4334011f;
    off[1] = 0.0f;
    off[2] = -7.58119392f;
    off[3] = 1.0f;
    s3 = D_01B0B1F8;

    rot[0] = 0.0f;
    a = s3->ang - 1.22173059f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    rot[1] = a;
    rot[2] = 0.0f;
    rot[3] = 0.0f;

    MMI_COPY_VEC_A3(v0, s3->v1480);
    vec3_add_rotated_offset(rot, v0, off);

    a = s3->ang - 1.74532926f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    rot[1] = a;

    sceVu0UnitMatrix(&m0[0][0]);
    sceVu0RotMatrix(&m0[0][0], &m0[0][0], rot);

    {
        float *dst;
        float sc = 0.100000001f;
        dst = m0[3];
        VU0_SCALE_XYZ_VF1(dst, v0, sc);
    }

    sceVu0InversMatrix(&m1[0][0], &m0[0][0]);

    pmin[0] = -4.9000001f;
    pmin[1] = 0.0f;
    pmin[2] = -4.9000001f;
    pmin[3] = 1.0f;
    pmax[0] = 4.80000019f;
    pmax[1] = 0.0f;
    pmax[2] = 4.80000019f;
    pmax[3] = 1.0f;
    yiRectToOMD(D_01B0B1FC, 0x80000, 0, 0, &m1[0][0], pmin, pmax, 1);

    {
        float *pcc0 = s3->v1510;
        MMI_COPY_VEC_A3(pcc0, pmin);
    }
    MMI_COPY_VEC_A3(s3->v1520, pmax);
}
