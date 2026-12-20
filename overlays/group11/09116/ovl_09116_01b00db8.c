#include "impact_particle.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "ovl_resident.h"
extern s32 D_01B06D14;
extern s32 D_01B06D18;
extern s32 D_01B06D1C;
extern s32 D_01B06D20;
extern u8 D_01B06D38[];
extern Oef2Hdr D_01B0C730;

extern ImpactParticle *func_01B013B8(void);
extern void func_01B022B8(s32, s32, float *);
extern ShapeAnimation **func_01B04BA8(void *, s32);
extern void func_01B059E0(ShapePlayer *, ShapeAnimation *);

static __inline__ float wrap_rad_9116(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void func_01B00DB8(void) {
    float mat0[16];
    float mat1[16];
    float pos[4];
    float off[4];
    s32 i;
    s32 frame;
    ImpactParticle *elem;
    ShapeAnimation *tex;

    if (D_01B06D18 > 0) {
        D_01B06D18--;
        return;
    }
    if (D_01B06D1C == 0) {
        if (D_01B06D20 > 0) {
            D_01B06D20--;
        }
        return;
    }
    D_01B06D1C--;

    {
        float rx;
        float ry;
        float pi;
        float f0;
        float fa0;

        f0 = func_002B3DB0(0.15707964f);
        rx = -2.268928f;
        fa0 = 1.5707964f;
        ry = -1.5707964f;
        rx = f0 + rx;
        f0 = func_002B3DB0(fa0);
        pi = 3.1415927f;
        ry = f0 + ry;

        func_002DD128(mat0);
        {
            float a = rx;
            if (a > pi) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            func_002DD270(mat0, mat0, a);
        }
        func_002DD318(mat0, mat0, wrap_rad_9116(ry));
    }

    func_01B022B8(-1, 16, mat1);
    func_002DCE38(mat1, mat1, mat0);

    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 7.0f;
    off[3] = 1.0f;
    func_002DD0C0(mat0, mat1);
    mat0[12] = mat0[13] = mat0[14] = 0.0f;
    func_002DCE08(off, mat0, off);

    MMI_COPY_LQ_A3(pos, &mat1[12]);
    MMI_COPY_SQ_A3(pos);
    __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(pos) : "memory");
    __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(off) : "memory");
    __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(pos) : "memory");

    frame = D_01B06D14;
    for (i = 0; i < 2; i++) {
        elem = func_01B013B8();
        if (elem == 0) {
            return;
        }
        tex = op_oef2_a_get(&D_01B0C730, 9, 0);
        MMI_COPY_LQ_A3(elem->motion.position, pos);
        MMI_COPY_SQ_A3(elem->motion.position);
        elem->motion.velocity[0] = 0.0f;
        elem->motion.velocity[1] = 0.0f;
        elem->motion.velocity[2] = func_002B3DB0(1.5f) + 2.5f;
        elem->motion.velocity[3] = 0.0f;
        func_002DCE08(elem->motion.velocity, mat1, elem->motion.velocity);
        elem->motion.velocity[3] = func_002B3DB0(3.1415927f);
        elem->motion.acceleration[0] = 0.0f;
        elem->motion.acceleration[1] = 0.0f;
        elem->motion.acceleration[2] = 0.0f;
        elem->motion.acceleration[3] = 1.0f;
        elem->motion.colorHold = (float)frame;
        func_01B059E0(&elem->motion.animation, tex);
        elem->motion.startColor.rgba[2] = 0x60;
        elem->motion.startColor.rgba[3] = (func_002EFD78() % 65) + 32;
        elem->motion.endColor.rgba[3] = 0;
        elem->colorDuration = 8;
        elem->scale = (func_002B3DF8(1.0f) + 1.0f) * 0.3f;
        elem->zOffset = -20.0f;
        elem->floorY = -6.0f;
        elem->delay = 0;

        elem = func_01B013B8();
        if (elem == 0) {
            return;
        }
        tex = *func_01B04BA8(D_01B06D38, 1);
        MMI_COPY_LQ_A3(elem->motion.position, pos);
        MMI_COPY_SQ_A3(elem->motion.position);
        elem->motion.velocity[0] = 0.0f;
        elem->motion.velocity[1] = 0.0f;
        elem->motion.velocity[2] = func_002B3DB0(1.0f) + 2.0f;
        elem->motion.velocity[3] = 0.0f;
        func_002DCE08(elem->motion.velocity, mat1, elem->motion.velocity);
        elem->motion.velocity[3] = func_002B3DB0(3.1415927f);
        elem->motion.acceleration[0] = 0.0f;
        elem->motion.acceleration[1] = 0.0f;
        elem->motion.acceleration[2] = 0.0f;
        elem->motion.acceleration[3] = 1.0f;
        elem->motion.colorHold = (float)frame;
        func_01B059E0(&elem->motion.animation, tex);
        elem->motion.endColor.rgba[3] = 0;
        elem->colorDuration = 8;
        elem->scale = (func_002B3DF8(1.0f) + 1.0f) * 0.5f;
        elem->zOffset = -20.0f;
        elem->floorY = -6.0f;
        elem->delay = 0;
    }

    elem = func_01B013B8();
    if (elem == 0) {
        return;
    }
    tex = *func_01B04BA8(D_01B06D38, 2);
    MMI_COPY_LQ_A3(elem->motion.position, pos);
    MMI_COPY_SQ_A3(elem->motion.position);
    elem->motion.velocity[0] = 0.0f;
    elem->motion.velocity[1] = 0.0f;
    elem->motion.velocity[2] = func_002B3DB0(1.0f) + 7.0f;
    elem->motion.velocity[3] = 0.0f;
    func_002DCE08(elem->motion.velocity, mat1, elem->motion.velocity);
    elem->motion.velocity[3] = func_002B3DB0(3.1415927f);
    elem->motion.acceleration[0] = 0.0f;
    elem->motion.acceleration[1] = 0.2f;
    elem->motion.acceleration[2] = 0.0f;
    elem->motion.acceleration[3] = 1.0f;
    elem->motion.colorHold = (float)frame;
    func_01B059E0(&elem->motion.animation, tex);
    elem->motion.endColor.rgba[3] = 0;
    elem->colorDuration = 8;
    elem->scale = (func_002B3DF8(0.5f) + 1.0f) * 0.01f;
    elem->zOffset = 0.0f;
    elem->floorY = 1000.0f;
    elem->delay = 0;
    elem->stopOnLastFrame = 1;
}
