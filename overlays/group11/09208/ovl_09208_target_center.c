#include "vector_ops.h"

#include "ovl_resident.h"
typedef struct {
    u8 bytes[0x290];
} Target_09208;

typedef struct {
    u8 pad00[0xB0];
    float origin[4];
    Target_09208 targets[8];
    u8 gap[0x1720 - 0xC0 - 8 * sizeof(Target_09208)];
    int count;
    u8 pad1724[0x10];
    u8 flags;
} TargetGroup_09208;

typedef struct {
    Target_09208 *target;
    float *result;
} PositionQuery;

typedef struct {
    float position[4];
    float sum[4];
    float origin[4];
    PositionQuery query;
} __attribute__((aligned(16))) CenterFrame;

typedef struct {
    TargetGroup_09208 *group;
    float *result;
    const float *origin;
} CenterCommand;

extern void func_01B13A60(PositionQuery *);

void func_01B100E8(CenterCommand *cmd)
{
    CenterFrame buffers;
    /* DEBT(REG): EE places the three vectors at the bottom of the stack frame. */
    /* DEBT(REG): Keep frame in $29 for the assignment from &buffers. */
    register CenterFrame *frame __asm__("$29");
    CenterCommand *command = cmd;
    TargetGroup_09208 *group = command->group;
    int i;
    float *result;
    float inverseCount;

    /* DEBT(ORDER): Keep command live across this point. */
    __asm__("" :  : "r"(command));
    if (group->flags & 8) {
        sceVu0SubVector(command->result, group->origin, command->origin);
        result = command->result;
    } else {
        i = 0;
        sceVu0CopyVector(frame->origin, command->origin);
        frame = &buffers;
        buffers.sum[0] = 0.0f;
        buffers.sum[1] = 0.0f;
        buffers.sum[2] = 0.0f;
        buffers.sum[3] = 1.0f;
        for (; i < group->count; i++) {
            frame = &buffers;
            {
                int stride = sizeof(Target_09208);
                int offset;
                TargetGroup_09208 *entry;
                buffers.query.result = buffers.position;
                offset = i * stride;
                entry = (TargetGroup_09208 *)((unsigned)offset + (unsigned)group);
                buffers.query.target = entry->targets;
            }
            func_01B13A60(&frame->query);
            OVL_VEC3_OP("vsub", buffers.position, buffers.position, buffers.origin);
            OVL_VEC3_OP("vadd", buffers.sum, buffers.sum, buffers.position);
        }
        inverseCount = 1.0f / group->count;
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(buffers.sum) : "memory");
        __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
        __asm__ volatile("qmtc2 %0, $vf30" : : "r"(inverseCount));
        __asm__ volatile("vmulx.xyz $vf29, $vf31, $vf30x");
        __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
        result = command->result;
        OVL_VEC3_OP("vadd", result, buffers.origin, buffers.position);
    }
    result[3] = 1.0f;
}
