#include "vu0.h"

typedef struct {
    float unused[4], angles[4], spin[4], position[4], velocity[4], accel[4];
} Particle;

typedef struct {
    char padding[PARTICLE_OFFSET];
    Particle particles[18];
} Effect;

extern Effect *PARTICLE_EFFECT;

static inline float advance_angle(float spin, float current)
{
    float angle = current + spin;
    if (angle > 3.1415927f) angle -= 6.2831855f;
    else if (angle < -3.1415927f) angle += 6.2831855f;

    return angle;
}

/* Integrate xyz while preserving the destination w component. */
#define ADD_IN_PLACE(dst, src) \
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\t" \
        "lqc2 $vf2, 0(%1)\n\t" \
        "vadd.xyz $vf1, $vf1, $vf2\n\t" \
        "sqc2 $vf1, 0(%0)" : : "r"(dst), "r"(src) : "memory")

/* The EE compiler keeps the velocity field as an induction pointer. */
#define ANGLE(velocity, i) (*(float *)((int)(velocity) - (48 - (i) * 4)))
#define SPIN(velocity, i) (*(float *)((int)(velocity) - (32 - (i) * 4)))

void PARTICLE_UPDATE(void)
{
    Particle *p = PARTICLE_EFFECT->particles;
    float *position = p->position, *velocity = p->velocity;
    int i;
    for (i = 17; i >= 0; position += 24, velocity += 24, i--, p++) {
        /* The original aligns this loop entry to eight bytes. */
        /* DEBT(FAKE): Handwritten template uses .align to control the emitted instructions. */
        __asm__ volatile(".align 3");
        ADD_IN_PLACE(velocity, p->accel);
        ADD_IN_PLACE(position, velocity);
        {
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 0). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 0). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            angle = ANGLE(velocity, 0);
            spin = SPIN(velocity, 0);
            next = advance_angle(spin, angle);
            ANGLE(velocity, 0) = next;
        }
        {
            float *dst;
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 1). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 1). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            dst = &p->angles[1];
            /* DEBT(ORDER): Keep dst live across this point. */
            __asm__("" : "+r"(dst));
            angle = ANGLE(velocity, 1);
            spin = SPIN(velocity, 1);
            next = advance_angle(spin, angle);
            *dst = next;
        }
        {
            float *dst = &p->angles[2];
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 2). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 2). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            spin = SPIN(velocity, 2);
            angle = ANGLE(velocity, 2);
            next = angle + spin;
            if (next > 3.1415927f) {
                dst = &p->angles[2];
                /* DEBT(ORDER): Keep dst live across this point. */
                __asm__("" : "+r"(dst));
                next -= 6.2831855f;
            } else if (next < -3.1415927f) {
                next += 6.2831855f;
            }
            *dst = next;
        }
    }
}
