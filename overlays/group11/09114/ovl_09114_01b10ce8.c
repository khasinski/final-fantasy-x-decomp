#include "../../camera_commands.h"

void func_01B10CE8(CameraTarget *command)
{
    void *target = command->target;
    command = command->object;
    if (target != 0) {
        ((CameraTargetState *)command)->vector30Source = target;
    } else {
        ((CameraTargetState *)command)->vector30Source = 0;
    }
}

void func_01B10D08(CameraTarget *command)
{
    void *target = command->target;
    command = command->object;
    if (target != 0) {
        ((CameraTargetState *)command)->vector50Source = target;
    } else {
        ((CameraTargetState *)command)->vector50Source = 0;
    }
}
