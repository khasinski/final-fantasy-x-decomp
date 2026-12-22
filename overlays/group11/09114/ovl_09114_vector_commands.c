#include "vu0_overlay.h"

#include "../../camera_commands.h"

void func_01B10D28(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x20, 0x30, vector);
}

void func_01B10D48(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW(state, 0x30, vector);
}

void func_01B10D68(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x10, 0x00, vector);
}
