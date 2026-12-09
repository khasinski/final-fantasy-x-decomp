#include "vu0.h"

#include "../../camera_commands.h"

void func_01B10D28(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x20, state);
    VU0_SQC2(31, 0x30, state);
}

void func_01B10D48(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x30, state);
}

void func_01B10D68(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    VU0_LQC2(31, 0, vector);
    VU0_SQC2(31, 0x10, state);
    VU0_SQC2(31, 0x00, state);
}
