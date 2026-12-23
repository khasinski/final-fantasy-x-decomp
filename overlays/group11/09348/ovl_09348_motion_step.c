#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    float velocity[4], acceleration[4];
    u16 spin[3];
    u8 pad26[2];
    int initialized;
} Motion_09348;

typedef struct {
    float position[4];
    float direction[4];
} Model_09348;

extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

/* Add the acceleration to xyz while preserving the original w component. */
#define ADD_ACCELERATION(velocity, accel) \
    VU0_ADD_XYZ_INPLACE(velocity, accel)

void debris_ballistic_spin_step(Motion_09348 *motion, Model_09348 *model, int rotation[3])
{
    float mat[16];
    float vec[4], angles[4];
    if (!motion->initialized) {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        vec[3] = 1.0f;
        vec3_dir_to_pitch_yaw(angles, vec, model->direction);
        angles[0] *= 0.5f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixX(mat, mat, angles[0]);
        sceVu0RotMatrixY(mat, mat, angles[1]);
        vec[2] = op_random(10.0f) + -50.0f;
        sceVu0ApplyMatrix(vec, mat, vec);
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
