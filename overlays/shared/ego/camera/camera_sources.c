#include "shared/camera/camera_commands.h"

void EgoCam_set_eye_src(CameraTarget *command)
{
    void *target = command->target;
    command = command->object;
    if (target != 0) {
        ((CameraTargetState *)command)->vector30Source = target;
    } else {
        ((CameraTargetState *)command)->vector30Source = 0;
    }
}

void EgoCam_set_target_src(CameraTarget *command)
{
    void *target = command->target;
    command = command->object;
    if (target != 0) {
        ((CameraTargetState *)command)->vector50Source = target;
    } else {
        ((CameraTargetState *)command)->vector50Source = 0;
    }
}
