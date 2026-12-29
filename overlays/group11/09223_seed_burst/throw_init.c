#include "common.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "shared/ego/api.h"

extern s32 ego_solve_arc_intercept(s32, float, float, float, float, float *, float *);

typedef struct {
    EgoVec base;
    float gravity;
} EgoVecThrow;

typedef struct {
    EgoVecThrow *node;
    EgoVec *pos;
    void *target;
    float speed;
    float gravity;
    s32 pickHigh;
} EgoVecThrowInit;

void EgoVecThrow_init_base(register EgoVecThrowInit *args) {
    EgoVecThrow *throwVec;
    EgoVec *pos;
    float m[16] __attribute__((aligned(16)));
    float launch[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    s32 i;

    throwVec = args->node;
    pos = args->pos;
    EgoNode_attach(args);
    vu0_vec3_sub(launch, args->target, &pos->v);
    launch[3] = vu0_vec3_length_xz(launch);
    angles[1] = -ego_vec_angle_xz(launch);
    launch[0] = args->speed;
    for (i = 0; i < 32; i++) {
        if (ego_solve_arc_intercept(args->pickHigh, launch[3], launch[1], args->gravity, launch[0], &launch[2], &angles[2])) {
            break;
        }
        launch[0] += 9.0f;
    }
    if (i == 32) {
    }
    args->speed = launch[0];
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, angles[2]);
    sceVu0RotMatrixY(m, m, angles[1]);
    launch[1] = launch[2] = launch[3] = 0.0f;
    sceVu0ApplyMatrix(&throwVec->base.v, m, launch);
    throwVec->gravity = args->gravity;
}
