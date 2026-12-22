#include "model_particle_scene.h"

extern PARTICLE_SCENE *PARTICLE_EFFECT;

static inline float advance_angle(float spin, float current)
{
    float angle = current + spin;
    if (angle > 3.1415927f) angle -= 6.2831855f;
    else if (angle < -3.1415927f) angle += 6.2831855f;

    return angle;
}

/* The EE compiler keeps the velocity field as an induction pointer. */
#define PARTICLE_FROM_VELOCITY(v) ((Particle *)((u8 *)(v) - ((u8 *)&((Particle *)0)->velocity - (u8 *)0)))
#define ANGLE(v, i) (PARTICLE_FROM_VELOCITY(v)->angles[i])
#define SPIN(v, i) (PARTICLE_FROM_VELOCITY(v)->spin[i])

void PARTICLE_UPDATE(void)
{
    Particle *p = PARTICLE_EFFECT->emitter.particles;
    float *position = p->position, *velocity = p->velocity;
    const int stride = sizeof(Particle) / sizeof(float);
    int i;
    for (i = 17; i >= 0; position += stride, velocity += stride, i--, p++) {
        /* The original aligns this loop entry to eight bytes. */
        /* DEBT(FAKE): Handwritten template uses .align to control the emitted instructions. */
        __asm__ volatile(".align 3");
        EMITTER_ADD_VECTOR(velocity, p->acceleration);
        EMITTER_ADD_VECTOR(position, velocity);
        ANGLE(velocity, 0) = advance_angle(SPIN(velocity, 0), ANGLE(velocity, 0));
        {
            float *dst = &p->angles[1];
            *dst = advance_angle(SPIN(velocity, 1), ANGLE(velocity, 1));
        }
        {
            float *dst = &p->angles[2];
            *dst = advance_angle(SPIN(velocity, 2), ANGLE(velocity, 2));
        }
    }
}
