#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    float start[4];
    float end[4];
    float delta[4];
    float start2[4];
    float end2[4];
    float delta2[4];
    u8 pad80[0x50];
    float duration;
    int tick;
    u8 padD8[0x10];
    unsigned flags;
} VectorTransition;

typedef struct {
    VectorTransition *transition;
    int enabled;
    float duration;
} TransitionCommand;

void func_01B0B1A0(TransitionCommand *command)
{
    /* DEBT(REG): retain the original EE operand allocation for the two vector deltas. */
    /* DEBT(REG): Keep transition in $8 for the assignment from command->duration. */
    register VectorTransition *transition __asm__("$8") = command->transition;
    int enabled = command->enabled;
    transition->duration = command->duration;
    transition->tick = 0;
    if (enabled) {
        transition->flags |= 1;
    } else {
        /* DEBT(REG): Keep nextStart in $7 for the VU0_LQC2 operands. */
        register float *nextStart __asm__("$7") = transition->start2;
        /* DEBT(REG): Keep delta in $6 for the VU0_KE_SUB_XYZW operands. */
        register float *delta __asm__("$6") = transition->delta;
        /* DEBT(REG): Keep end in $5 for the VU0_KE_SUB_XYZW operands. */
        register float *end __asm__("$5") = transition->end;
        /* DEBT(REG): Keep start in $4 for the VU0_KE_SUB_XYZW operands. */
        register float *start __asm__("$4") = transition->start;
        /* DEBT(REG): Keep nextDelta in $3 for the VU0_SQC2_NR operands. */
        register float *nextDelta __asm__("$3") = transition->delta2;
        /* DEBT(REG): Keep nextEnd in $2 for the VU0_LQC2 operands. */
        register float *nextEnd __asm__("$2") = transition->end2;
        transition->flags &= ~1U;
        VU0_KE_SUB_XYZW(delta, end, start);
        VU0_LQC2(31, 0, nextEnd);
        VU0_LQC2(30, 0, nextStart);
        VU0_OP("vsub.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2_NR(31, 0, nextDelta);
    }
}
