#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    EgoChr *target;
    float *result;
} PositionQuery;

typedef struct {
    float position[4];
    float sum[4];
    float origin[4];
    PositionQuery query;
} __attribute__((aligned(16))) CenterFrame;

typedef struct {
    TargetGroup *group;
    float *result;
    const float *origin;
} EgoTgtsFallCenterArg;


static __inline__ float *copy_origin_vec(float *dst, const float *src)
{
    sceVu0CopyVector(dst, (float *)src);
    return dst;
}

static __inline__ PositionQuery *query_pos(PositionQuery *q)
{
    EgoChr_get_optpos17_thunk(q);
    return q;
}

void EgoTgts_compute_center(EgoTgtsFallCenterArg *cmd)
{
    CenterFrame buffers;
    EgoTgtsFallCenterArg *command = cmd;
    TargetGroup *group = command->group;
    int i;
    float *result;
    float inverseCount;

    if (group->flags & 8) {
        sceVu0SubVector(command->result, (float *)&group->special_position, command->origin);
        result = command->result;
    } else {
        i = 0;
        copy_origin_vec(buffers.origin, command->origin);
        buffers.sum[0] = 0.0f;
        buffers.sum[1] = 0.0f;
        buffers.sum[2] = 0.0f;
        buffers.sum[3] = 1.0f;
        for (; i < group->count; i++) {
            {
                int stride = sizeof(Target);
                int offset;
                TargetGroup *entry;
                buffers.query.result = buffers.position;
                offset = i * stride;
                entry = (TargetGroup *)((u8 *)group + offset);
                buffers.query.target = &entry->targets[0].character;
            }
            query_pos(&buffers.query);
            OVL_VEC3_SUB(buffers.position, buffers.position, buffers.origin);
            OVL_VEC3_ADD(buffers.sum, buffers.sum, buffers.position);
        }
        inverseCount = 1.0f / group->count;
        OVL_VEC3_SCALE_SPLIT(buffers.position, buffers.sum, inverseCount);
        result = command->result;
        OVL_VEC3_ADD(result, buffers.origin, buffers.position);
    }
    result[3] = 1.0f;
}
