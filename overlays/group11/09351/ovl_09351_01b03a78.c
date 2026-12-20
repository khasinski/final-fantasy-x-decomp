#include "model_particle_scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"

extern u8 D_01B0D6B8[];

extern AnimatedParticleSlot *func_01B0CD08(void);
extern ShapeAnimation **func_01B090A8(void *, s32);
extern void func_01B09EE0(ShapePlayer *, ShapeAnimation *);

/* Tier-1 MMI quadword vector copy (matches Sony libvu0 inline copy). */
static inline void copyVec128(float *dst, const float *src)
{
    __asm__ volatile(
        "lq $7, 0(%1)\n\t"
        "sq $7, 0(%0)"
        :
        : "r"(dst), "r"(src)
        : "$7", "memory"
    );
}

void func_01B03A78(ParticleModel *s2)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    float v90[4];
    AnimatedParticleSlot *p;
    s32 i;

    if (s2->frame >= 0x15) {
        s2->update = 0;
        return;
    }

    func_002DD128(m00);
    v90[0] = 0.0f;
    v90[1] = 0.0f;
    v90[3] = 1.0f;

    for (i = 0; i < 8 && (p = func_01B0CD08()) != 0; i++) {
        func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 0));
        copyVec128(p->pos, s2->position);
        p->pos[1] += func_002B3DB0(100.0f);
        func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
        v90[2] = func_002B3DB0(80.0f);
        func_002DCE08(v80, m40, v90);
        p->pos[0] += v80[0];
        p->pos[2] += v80[2];
        p->velocity[0] = v80[0] * 0.01f + func_002B3DB0(0.3f);
        p->velocity[1] = func_002B3DB0(0.3f);
        p->velocity[2] = v80[2] * 0.01f + func_002B3DB0(0.3f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.05f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.15f;
        p->scaleFactor = 0.5f;
        p->scaleDuration = 0x40;
        p->scaleFrame = 0;
        p->life = 0x40;
        p->colorDuration = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }

    if (s2->frame < 0xB) {
        for (i = 0; i < 2 && (p = func_01B0CD08()) != 0; i++) {
            func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 5));
            copyVec128(p->pos, s2->position);
            p->pos[1] += func_002B3DB0(100.0f);
            func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
            v90[2] = func_002B3DF8(40.0f) + 30.0f;
            func_002DCE08(v80, m40, v90);
            p->pos[0] += v80[0];
            p->pos[2] += v80[2];
            p->velocity[0] = v80[0] * 0.03f + func_002B3DB0(0.2f);
            p->velocity[1] = func_002B3DB0(0.2f);
            p->velocity[2] = v80[2] * 0.03f + func_002B3DB0(0.2f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.02f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.5f;
            p->life = 0x18;
            p->colorDuration = 0xC;
            p->colorFrame = -0xC;
            p->endColor.rgba[3] = 0;
            p->delay = 0;
        }
    }
}
