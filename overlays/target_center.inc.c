#include "vector_ops.h"

typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target;

typedef struct {
    Target targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup;

typedef struct {
    TargetGroup *group;
    float *result;
    const float *origin;
} CenterCommand;

extern void sceVu0CopyVector(float *, const float *);
extern void MsGetChrBtlPos(int, float *);
extern float MsGetChrGround(int);

static __inline__ void compute_target_center(CenterCommand *cmd)
{
    float position[4];
    float sum[4];
    float origin[4];
    TargetGroup *group = cmd->group;
    int i;
    float inverseCount;
    float *result;

    sceVu0CopyVector(origin, cmd->origin);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < group->count; i++) {
        Target *target = &group->targets[i];
        MsGetChrBtlPos(target->actor, position);
        OVL_VEC3_OP("vsub", position, position, origin);
        OVL_VEC3_OP("vadd", sum, sum, position);
    }
    inverseCount = 1.0f / group->count;
    VU0_KE_SCALE_XYZ(position, sum, inverseCount);
    result = cmd->result;
    OVL_VEC3_OP("vadd", result, origin, position);
#if !USE_GROUND_HEIGHT
    result[3] = 1.0f;
#else
    cmd->result[1] = MsGetChrGround(group->targets[0].actor);
    cmd->result[3] = 1.0f;
#endif
}

void CENTER_FUNCTION(CenterCommand *cmd)
{
    compute_target_center(cmd);
}
