#include "model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *EFFECT;
extern struct YiMesh1854D8 *BOUNDS_BUFFER;
extern void OFFSET_POINT(float *, float *, float *);
extern void sceVu0UnitMatrix(float *);
extern void sceVu0RotMatrix(float *, float *, float *);
extern void sceVu0InversMatrix(float *, float *);
extern int yiRectToOMD(void *buf, int size, void *aux, int flags, void *matrix, float *min, float *max, int debug);

void BUILD_BOUNDS(void)
{
    float m0[4][4];
    float m1[4][4];
    float v0[4];
    float rot[4];
    float off[4];
    float pmin[4];
    float pmax[4];
    ParticleScene9607 *scene;
    float a;
    s32 bits;

    off[0] = 31.433401107788086f;
    off[1] = 0.0f;
    off[2] = 0.4188059866428375f;
    off[3] = 1.0f;
    scene = EFFECT;

    rot[0] = 0.0f;
    a = scene->facing[1] - 1.22173059f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    rot[1] = a;
    rot[2] = 0.0f;
    rot[3] = 0.0f;

    MMI_COPY_VEC_A3(v0, scene->source);
    OFFSET_POINT(rot, v0, off);

    a = scene->facing[1] - 1.74532926f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    rot[1] = a;

    sceVu0UnitMatrix(&m0[0][0]);
    sceVu0RotMatrix(&m0[0][0], &m0[0][0], rot);

    {
        float sc = 0.100000001f;
        float *dst;
        dst = m0[3];
        /* DEBT(ORDER): Materialize the translation address before transferring the scale. */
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
    yiRectToOMD(BOUNDS_BUFFER, 0x80000, 0, 0, &m1[0][0], pmin, pmax, 1);

    {
        float *minimum = scene->bounds.min;
        MMI_COPY_VEC_A3(minimum, pmin);
    }
    MMI_COPY_VEC_A3(scene->bounds.max, pmax);
}
