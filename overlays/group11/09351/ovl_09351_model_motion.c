#include "vu0.h"

typedef struct {
    float accel[4];
    float velocity[4];
    int remaining;
} Motion;

typedef struct {
    char pad[0x1700];
    Motion motion;
    char gap[0x23DC - 0x1724];
    int timer[4];
} Effect;

typedef struct {
    char pad[0x60];
    float scale[4];
    char gap[0x60];
    float position[4];
} Model;

extern Effect *D_01B0E828;
extern void func_002DD068(float *, float *, float);
extern void func_01B0C650(int *, int);
extern void func_01B03778(float *);

#define ADD_IN_PLACE(dst, src) do { \
    VU0_LQC2(1, 0, dst); \
    VU0_LQC2(2, 0, src); \
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2"); \
    VU0_SQC2(1, 0, dst); \
} while (0)

void func_01B03800(Model *model)
{
    Effect *effect = D_01B0E828;
    Motion *motion = &effect->motion;
    float scale;
    float *velocity;

    if (motion->remaining > 0) {
        float t = (float)motion->remaining / 43.0f;
        scale = (1.0f - t) * 0.05f + t * 0.0f;
        if (--motion->remaining == 0) {
            int *timer;
            int duration;

            func_002DD068(motion->accel, motion->accel, 10.0f);
            timer = effect->timer;
            duration = 60;
            /* Materialize the duration before initializing the timer. */
            /* DEBT(ORDER): Require duration at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(duration));
            effect->timer[0] = 0;
            timer[1] = duration;
            timer[2] = 0;
            timer[3] = 0;
            func_01B0C650(timer, 20);
        }
        func_01B03778(model->position);
    } else {
        scale = 0.05f;
    }
    velocity = motion->velocity;
    model->scale[0] = model->scale[1] = model->scale[2] = model->scale[3] = scale;
    ADD_IN_PLACE(velocity, motion->accel);
    ADD_IN_PLACE(model->position, velocity);
}
