#include "vu0.h"

typedef struct {
    float velocity[4];
    float acceleration[4];
    u16 age;
    u8 state;
    u8 pad;
    int spin[3];
} Particle;

typedef struct {
    u8 pad00[0xA0];
    float position[4];
    float direction[4];
    u8 padC0[0x10];
    int rotation[3];
    u8 padDC[0x6C];
    void *data;
} Model;

extern Particle PARTICLES[];
extern int PARTICLE_INDEX;
extern u8 MODEL_DATA[];
extern u32 func_001ACEA0(void);

/* Normalize the model direction, then vary its speed and vertical component
 * with two successive values from the VU random generator. */
#define RANDOM_VELOCITY(out, dir, params) \
    __asm__ volatile ("lqc2 $vf30, 0(%1)\n\t" \
        "vmul.xyz $vf31, $vf30, $vf30\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vsqrt Q, $vf31x\n\t" \
        "lqc2 $vf29, 0(%2)\n\t" \
        "vrnext.x $vf28, R\n\t" \
        "vsubw.x $vf28, $vf28, $vf0w\n\t" \
        "vmulx.z $vf29, $vf29, $vf28x\n\t" \
        "vaddz.w $vf29, $vf29, $vf29z\n\t" \
        "vwaitq\n\t" \
        "vaddq.x $vf31, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf31x\n\t" \
        "vrnext.x $vf28, R\n\t" \
        "vsubw.x $vf28, $vf28, $vf0w\n\t" \
        "vmulx.x $vf29, $vf29, $vf28x\n\t" \
        "vaddy.x $vf29, $vf29, $vf29y\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf30, Q\n\t" \
        "vmulx.xyz $vf31, $vf31, $vf29x\n\t" \
        "vsubw.y $vf31, $vf31, $vf29w\n\t" \
        "sqc2 $vf31, 0(%0)" : : "r"(out), "r"(dir), "r"(params) : "memory")

void UPDATE_PARTICLE(Model *model)
{
    Particle *p = &PARTICLES[PARTICLE_INDEX];
    float params[4];
    float *position;
    int *rotation;

again:
    switch (p->state) {
    case 0:
        model->data = MODEL_DATA;
        p->state = 1;
        break;
    case 1: {
        int random;
        int shift;
        params[0] = 12.0f;
        params[1] = 1.8000001f;
        params[2] = 10.0f;
        params[3] = 3.0f;
        RANDOM_VELOCITY(p->velocity, model->direction, params);
        random = func_001ACEA0();
        shift = (u32)random >> 30;
        p->spin[0] = ((random & 1023) << shift) << 2;
        p->spin[1] = (((random >> 10) & 1023) << shift) << 2;
        p->spin[2] = (((random >> 20) & 1023) << shift) << 2;
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0f;
        p->acceleration[2] = -0.9f;
        p->age = 0;
        p->state = 2;
        break;
    }
    case 2:
        if (p->age >= ACTIVATION_AGE) {
            p->state = 3;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 3:
        position = model->position;
        rotation = model->rotation;
        RC_VEC3_ADD(p->velocity, p->velocity, p->acceleration);
        position[0] += p->velocity[0];
        rotation[0] += p->spin[0];
        position[1] += p->velocity[1];
        rotation[1] += p->spin[1];
        position[2] += p->velocity[2];
        rotation[2] += p->spin[2];
        break;
    }
    p->age++;
    PARTICLE_INDEX++;
}
