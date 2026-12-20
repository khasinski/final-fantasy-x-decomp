#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
extern u8 D_01B0DBB0[];

extern float func_01B01880(s32);
extern void func_01B019A8(s32, float *, s32);
extern void func_01B05690(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B07E00(void);

void ovl_09360_01b01330(void)
{
    float m0[4][4];
    float m1[4][4];
    float base[4];
    float off[4];
    float ang;
    AnimatedParticleSlot *p;
    s32 i;

    ang = func_01B01880(-1);
    func_01B019A8(-1, base, 3);

    func_002DD128(&m1[0][0]);
    func_002DD318(&m1[0][0], &m1[0][0], ang);
    off[0] = 8.0f;
    off[2] = 20.0f;
    off[1] = 0.0f;
    off[3] = 0.0f;
    func_002DCE08(off, &m1[0][0], off);
    {
        VU0_ADD_XYZ_INPLACE(base, off);
    }

    func_002DD128(&m0[0][0]);
    m0[2][2] = 1.2f;
    func_002DD318(&m0[0][0], &m0[0][0], ang);

    for (i = 0; i < 28; ) {
        float sc;
        float f;
        p = func_01B07E00();
        if (p == 0) {
            break;
        }
        i++;
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = func_002B3DF8(30.0f) + 15.0f;
        off[3] = 0.0f;
        func_002DD128(&m1[0][0]);
        func_002DD318(&m1[0][0], &m1[0][0], func_002B3DB0(3.14159274f));
        func_002DCE38(&m1[0][0], &m0[0][0], &m1[0][0]);
        func_002DCE08(off, &m1[0][0], off);
        sc = func_002B3DF8(0.02f);
        func_01B05690(&p->animation, func_002B49A0(D_01B0DBB0, 9, 1));
        p->pos[0] = base[0] + off[0];
        p->pos[1] = base[1] - 8.0f;
        p->pos[2] = base[2] + off[2];
        p->pos[3] = 1.0f;
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -func_002B3DF8(0.02f);
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->velocity[0] = off[0] * sc;
        p->velocity[1] = 0.0f;
        p->velocity[2] = off[2] * sc;
        p->angle = func_002B3DB0(3.14159274f);
        f = func_002B3DF8(0.5f) + 1.0f;
        p->startColor.rgba[3] = 96;
        p->endColor.rgba[3] = 0;
        p->life = 32;
        p->colorDuration = 32;
        p->baseScale = f * 0.5f;
    }
}
