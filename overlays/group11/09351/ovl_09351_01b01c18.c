#include "model_particle_scene.h"

#include "ovl_resident.h"
#include "vu0.h"
extern ParticleScene9351 *D_01B0E828;
extern struct YiMesh1854D8 *D_01B0E82C;
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void sceVu0RotMatrix(float *, float *, float *);

void ovl_09351_01b01c18(void)
{
    float m0[4][4];
    float m1[4][4];
    float v0[4];
    float rot[4];
    float off[4];
    float pmin[4];
    float pmax[4];
    ParticleScene9351 *s3;
    float a;
    s32 bits;

    off[0] = 23.4334011f;
    off[1] = 0.0f;
    off[2] = -7.58119392f;
    off[3] = 1.0f;
    s3 = D_01B0E828;

    rot[0] = 0.0f;
    a = s3->facing[1] - 1.22173059f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    rot[1] = a;
    rot[2] = 0.0f;
    rot[3] = 0.0f;

    MMI_COPY_VEC_A3(v0, s3->front);
    vec3_add_rotated_offset(rot, v0, off);

    a = s3->facing[1] - 1.74532926f;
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
        /* DEBT(ORDER): Materialize the translation address before moving the scale into the VU. */
        __asm__ volatile("mfc1     %0, %1\n"
                         "lqc2     $vf1, 0(%2)\n"
                         "qmtc2    %0, $vf2\n"
                         "vmulx.xyz $vf1, $vf1, $vf2x\n"
                         "sqc2     $vf1, 0(%3)"
                         : "=&r"(bits)
                         : "f"(sc), "r"(v0), "r"(dst)
                         : "memory");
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
    yiRectToOMD(D_01B0E82C, 0x80000, 0, 0, &m1[0][0], pmin, pmax, 1);

    {
        float *pcc0 = s3->bounds.min;
        MMI_COPY_VEC_A3(pcc0, pmin);
    }
    MMI_COPY_VEC_A3(s3->bounds.max, pmax);
}
