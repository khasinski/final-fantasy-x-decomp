#include "vu0.h"

typedef struct {
    u8 *object;
    const float *vector;
} VectorCommand;

void func_01B10D28(VectorCommand *command)
{
    u8 *state = command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x20, state);
    VU0_SQC2(31, 0x30, state);
}

void func_01B10D48(VectorCommand *command)
{
    u8 *state = command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x30, state);
}

void func_01B10D68(VectorCommand *command)
{
    u8 *state = command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x10, state);
    VU0_SQC2(31, 0x00, state);
}
