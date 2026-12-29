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

void EgoVecThrow_init_base(register EgoVecThrowInit *a0) {
    EgoVecThrow *p0;
    EgoVec *p1;
    float m[16] __attribute__((aligned(16)));
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    s32 i;

    p0 = a0->node;
    p1 = a0->pos;
    EgoNode_attach(a0);
    vu0_vec3_sub(v0, a0->target, &p1->v);
    v0[3] = vu0_vec3_length_xz(v0);
    v1[1] = -ego_vec_angle_xz(v0);
    v0[0] = a0->speed;
    for (i = 0; i < 32; i++) {
        if (ego_solve_arc_intercept(a0->pickHigh, v0[3], v0[1], a0->gravity, v0[0], &v0[2], &v1[2])) {
            break;
        }
        v0[0] += 9.0f;
    }
    if (i == 32) {
    }
    a0->speed = v0[0];
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, v1[2]);
    sceVu0RotMatrixY(m, m, v1[1]);
    v0[1] = v0[2] = v0[3] = 0.0f;
    sceVu0ApplyMatrix(&p0->base.v, m, v0);
    p0->gravity = a0->gravity;
}
