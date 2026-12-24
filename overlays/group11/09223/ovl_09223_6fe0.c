#include "common.h"

#include "ovl_resident.h"
extern void EgoNode_attach(void *);
extern void vu0_vec3_sub(void *, void *, void *);
extern float vu0_vec3_length_xz(void *);
extern float ego_vec_angle_xz(void *);
extern s32 ego_solve_arc_intercept(void *, float, float, float, float, float *, float *);

typedef struct {
    u8 pad00[0x20];
    float unk20[4];
    float unk30;
} Sub6FE0;

typedef struct {
    Sub6FE0 *unk00;
    Sub6FE0 *unk04;
    void *unk08;
    float unk0C;
    float unk10;
    void *unk14;
} Arg6FE0;

void EgoVecThrow_init_base(register Arg6FE0 *a0) {
    Sub6FE0 *p0;
    Sub6FE0 *p1;
    float m[16] __attribute__((aligned(16)));
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    s32 i;

    p0 = a0->unk00;
    p1 = a0->unk04;
    EgoNode_attach(a0);
    vu0_vec3_sub(v0, a0->unk08, p1->unk20);
    v0[3] = vu0_vec3_length_xz(v0);
    v1[1] = -ego_vec_angle_xz(v0);
    v0[0] = a0->unk0C;
    for (i = 0; i < 32; i++) {
        if (ego_solve_arc_intercept(a0->unk14, v0[3], v0[1], a0->unk10, v0[0], &v0[2], &v1[2])) {
            break;
        }
        v0[0] += 9.0f;
    }
    if (i == 32) {
    }
    a0->unk0C = v0[0];
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, v1[2]);
    sceVu0RotMatrixY(m, m, v1[1]);
    v0[1] = v0[2] = v0[3] = 0.0f;
    sceVu0ApplyMatrix(p0->unk20, m, v0);
    p0->unk30 = a0->unk10;
}
