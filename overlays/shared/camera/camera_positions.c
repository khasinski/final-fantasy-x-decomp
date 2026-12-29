#include "shared/draw/vu0_overlay.h"
#include "camera_commands.h"
#include "shared/ego/camera/cam_type.h"

void EgoCam_set_target(CameraVectorCommand *command)
{
    EgoCam *cam = command->object;
    EgoFloat4 *state = &cam->eye;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x20, 0x30, vector);
}

void EgoCam_set_target_goal(CameraVectorCommand *command)
{
    EgoCam *cam = command->object;
    EgoFloat4 *state = &cam->eye;
    const float *vector = command->vector;
    OVL_COPY_ROW(state, 0x30, vector);
}

void EgoCam_set_eye(CameraVectorCommand *command)
{
    EgoCam *cam = command->object;
    EgoFloat4 *state = &cam->eye;
    const float *vector = command->vector;
    OVL_COPY_ROW_2(state, 0x10, 0x00, vector);
}
