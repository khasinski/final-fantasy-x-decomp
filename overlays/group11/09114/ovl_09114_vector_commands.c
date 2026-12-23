#include "vu0_overlay.h"

#include "../../camera_commands.h"

void EgoCam_set_target(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x20, 0x30, vector);
}

void EgoCam_set_target_goal(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW(state, 0x30, vector);
}

void EgoCam_set_eye(CameraVectorCommand *command)
{
    u8 *state = (u8 *)command->object + 0x20;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x10, 0x00, vector);
}
