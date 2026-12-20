#include "p8_character_path.h"
#include "animated_particle_slot.h"
#include "ovl_resident.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern u8 D_01B06490[];

extern void func_01B015A8(int, Vec4 *, int);
extern ShapeAnimation **func_01B04458(void *, int);
extern void func_01B05290(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B05CC0(void);

void ovl_09398_0f08(P8CharacterPath *path)
{
    Vec4 v0;
    AnimatedParticleSlot *p;

    func_01B015A8(-1, &v0, 0);
    p = func_01B05CC0();
    if (p != 0) {
        func_01B05290(&p->animation, *func_01B04458(D_01B06490, 0));
        MMI_COPY_VEC_A3(&p->pos, &v0);
        {
            float r = func_002B3DB0(2.0f);
            float fx = p->pos[0];
            fx += r;
            p->pos[0] = fx;
        }
        p->pos[1] -= 2.0f;
        p->pos[2] += func_002B3DB0(2.0f);
        p->velocity[0] = func_002B3DB0(0.2f);
        p->velocity[1] = func_002B3DB0(0.1f) + (-0.3f);
        p->velocity[2] = func_002B3DB0(0.2f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = p->velocity[0] * 0.02f;
        p->acceleration[1] = p->velocity[1] * 0.02f;
        p->acceleration[2] = p->velocity[2] * 0.02f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.5f) + 1.0f) * 0.5f;
        p->life = 32;
        p->colorDuration = 32;
        p->startColor.rgba[0] = 250;
        p->startColor.rgba[1] = 250;
        p->startColor.rgba[2] = 250;
        p->endColor.rgba[0] = 250;
        p->endColor.rgba[1] = 250;
        p->endColor.rgba[2] = 250;
        p->endColor.rgba[3] = 0;
        p = func_01B05CC0();
        if (p != 0) {
            func_01B05290(&p->animation, *func_01B04458(D_01B06490, 1));
            MMI_COPY_VEC_A3(&p->pos, &v0);
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] -= 2.0f;
            p->pos[2] += func_002B3DB0(2.0f);
            p->velocity[0] = func_002B3DB0(0.5f);
            p->velocity[1] = func_002B3DB0(0.5f) + (-2.0f);
            p->velocity[2] = func_002B3DB0(0.5f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = p->velocity[0] * (-0.01f);
            p->acceleration[1] = p->velocity[1] * (-(func_002B3DB0(0.02f) + 0.1f));
            p->acceleration[2] = p->velocity[2] * (-0.01f);
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.5f) + 1.0f) * 0.03f;
            p->life = 24;
            p->colorDuration = 0;
        }
    }
}
