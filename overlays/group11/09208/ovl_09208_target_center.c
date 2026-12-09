#include "vector_ops.h"

typedef struct {
    u8 bytes[0x290];
} Target;

typedef struct {
    u8 pad00[0xB0];
    float origin[4];
    Target targets[8];
    u8 gap[0x1720 - 0xC0 - 8 * sizeof(Target)];
    int count;
    u8 pad1724[0x10];
    u8 flags;
} TargetGroup;

typedef struct {
    Target *target;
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
} CenterCommand;

extern void func_002DD0B0(float *, const float *);
extern void func_01B13A60(PositionQuery *);
extern void func_002DD038(float *, const float *, const float *);

void func_01B100E8(CenterCommand *cmd)
{
    CenterFrame buffers;
    /* DEBT(REG): EE places the three vectors at the bottom of the stack frame. */
    /* DEBT(REG): Keep frame in $29 for the assignment from &buffers. */
    register CenterFrame *frame __asm__("$29");
    /* DEBT(REG): Keep command in $19 for the func_002DD038 operands. */
    register CenterCommand *command __asm__("$19") = cmd;
    /* DEBT(REG): Keep group in $18 for the test (group->flags & 8). */
    register TargetGroup *group __asm__("$18") = command->group;
    /* DEBT(REG): Keep i in $17 for the assignment from 0. */
    register int i __asm__("$17");
    /* DEBT(REG): Keep result in $4 for the func_002DD038 operands. */
    register float *result __asm__("$4");
    float inverseCount;

    /* DEBT(ORDER): Keep command live across this point. */
    __asm__("" : "+r"(command));
    if (group->flags & 8) {
        func_002DD038(command->result, group->origin, command->origin);
        result = command->result;
    } else {
        i = 0;
        frame = &buffers;
        /* DEBT(ORDER): Keep frame live across this point. */
        __asm__("" : "+r"(frame));
        func_002DD0B0(frame->origin, command->origin);
        buffers.sum[0] = 0.0f;
        buffers.sum[1] = 0.0f;
        buffers.sum[2] = 0.0f;
        buffers.sum[3] = 1.0f;
        for (; i < group->count; i++) {
            /* DEBT(REG): Keep current in $29 for the func_01B13A60 operands. */
            register CenterFrame *current __asm__("$29") = &buffers;
            /* DEBT(ORDER): Keep current live across this point. */
            __asm__("" : "+r"(current));
            {
                /* DEBT(REG): retain the EE query setup and target stride scheduling. */
                /* DEBT(REG): Keep stride in $2 for the assignment to offset. */
                register int stride __asm__("$2") = sizeof(Target);
                /* DEBT(REG): Keep offset in $3 for the assignment from i * stride. */
                register int offset __asm__("$3");
                /* DEBT(REG): Keep entry in $2 for the assignment from (TargetGroup *)((unsigned)offset + (unsigned)group). */
                register TargetGroup *entry __asm__("$2");
                /* DEBT(ORDER): Require stride at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(stride));
                buffers.query.result = buffers.position;
                /* DEBT(ORDER): Keep stride live across this point with buffers.query.result available. */
                __asm__("" : "+r"(stride) : "m"(buffers.query.result));
                offset = i * stride;
                /* DEBT(ORDER): Keep current live across this point with offset available. */
                __asm__("" : "+r"(current) : "r"(offset));
                entry = (TargetGroup *)((unsigned)offset + (unsigned)group);
                /* DEBT(ORDER): Keep entry live across this point. */
                __asm__("" : "+r"(entry));
                buffers.query.target = entry->targets;
            }
            func_01B13A60(&current->query);
            OVL_VEC3_OP("vsub", buffers.position, buffers.position, buffers.origin);
            OVL_VEC3_OP("vadd", buffers.sum, buffers.sum, buffers.position);
        }
        inverseCount = 1.0f / group->count;
        VU0_LQC2(31, 0, buffers.sum);
        VU0_LQC2(29, 0, buffers.position);
        VU0_QMTC2(30, inverseCount);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, buffers.position);
        result = command->result;
        OVL_VEC3_OP("vadd", result, buffers.origin, buffers.position);
    }
    result[3] = 1.0f;
}
