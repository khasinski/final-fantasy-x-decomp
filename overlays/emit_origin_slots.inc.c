#include "animated_particle_slot.h"
#include "model_particle_scene.h"

extern ParticleScene9607 *EFFECT;
extern P8PppMgr RESOURCES[];

extern AnimatedParticleSlot *ALLOC_SLOT(void);
extern ShapeAnimation **GET_ANIMATION(P8PppMgr *, s32);
extern void PLAY_SHAPE(ShapePlayer *, ShapeAnimation *);
extern void sceVu0UnitMatrix(float (*)[4]);
extern float op_random(float);
extern float op_random_p(float);
extern void sceVu0RotMatrixY(float (*)[4], float (*)[4], float);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);

void EMIT_ORIGIN(void) {
    float mat[4][4];
    float offset[4];
    float radial[4];
    float *origin = EFFECT->origin;
    s32 i;

    radial[0] = 0.0f;
    radial[1] = 0.0f;
    radial[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = ALLOC_SLOT();
        if (p == 0) {
            break;
        }
        PLAY_SHAPE(&p->animation, *GET_ANIMATION(RESOURCES, 5));
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
        radial[2] = op_random(100.0f);
        sceVu0ApplyMatrix(offset, mat, radial);

        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1, $vf1, $vf2\n"
                         "sqc2     $vf1, 0(%2)"
                         :
                         : "r"(origin), "r"(offset), "r"(p->pos)
                         : "memory");

        p->pos[1] += op_random(30.0f) + 10.0f;
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = -op_random_p(0.1f);
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = p->velocity[1] * -0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        {
            float sc = (op_random(0.2f) + 1.0f) * 0.1f;
            p->colorDuration = 0x10;
            p->colorFrame = -0x10;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 0x20;
            p->baseScale = sc;
            p->scaleFrame = 0;
            p->life = 0x20;
            p->endColor.rgba[3] = 0;
        }
    }
}
