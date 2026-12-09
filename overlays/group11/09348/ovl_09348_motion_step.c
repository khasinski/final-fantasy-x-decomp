#include "vu0.h"

typedef struct {
    float velocity[4], acceleration[4];
    u16 spin[3];
    u8 pad26[2];
    int initialized;
} Motion;

typedef struct {
    float position[4];
    float direction[4];
} Model;

extern void func_01B06FE0(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);
extern float func_002B3DB0(float);
extern void func_002DCE08(float *, float *, float *);
extern int func_002EFD78(void);

/* Add the acceleration to xyz while preserving the original w component. */
#define ADD_ACCELERATION(velocity, accel) \
    __asm__ volatile ("lqc2 $vf1, 0(%0)\n\t" \
                      "lqc2 $vf2, 0(%1)\n\t" \
                      "vadd.xyz $vf1, $vf1, $vf2\n\t" \
                      "sqc2 $vf1, 0(%0)" : : "r"(velocity), "r"(accel) : "memory")

void func_01B02848(Motion *motion, Model *model, int rotation[3])
{
    float mat[16];
    float vec[4], angles[4];
    if (!motion->initialized) {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        vec[3] = 1.0f;
        func_01B06FE0(angles, vec, model->direction);
        angles[0] *= 0.5f;
        func_002DD128(mat);
        func_002DD270(mat, mat, angles[0]);
        func_002DD318(mat, mat, angles[1]);
        vec[2] = func_002B3DB0(10.0f) + -50.0f;
        func_002DCE08(vec, mat, vec);
        motion->velocity[0] = vec[0];
        motion->velocity[1] = vec[1];
        motion->velocity[2] = vec[2];
        motion->velocity[3] = 0.0f;
        motion->acceleration[0] = vec[0] * -0.01f;
        motion->acceleration[1] = 4.0f;
        motion->acceleration[2] = vec[0] * -0.01f;
        motion->acceleration[3] = 0.0f;
        motion->spin[0] = func_002EFD78() % 2049 - 1024;
        motion->spin[1] = func_002EFD78() % 2049 - 1024;
        motion->spin[2] = func_002EFD78() % 2049 - 1024;
        motion->initialized = 1;
    }
    ADD_ACCELERATION(motion->velocity, motion->acceleration);
    model->position[0] += motion->velocity[0];
    model->position[1] += motion->velocity[1];
    model->position[2] += motion->velocity[2];
    rotation[0] = (rotation[0] + motion->spin[0]) & 0xFFFF;
    rotation[1] = (rotation[1] + motion->spin[1]) & 0xFFFF;
    rotation[2] = (rotation[2] + motion->spin[2]) & 0xFFFF;
}
