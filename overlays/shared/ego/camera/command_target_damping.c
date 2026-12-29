#include "shared/camera/camera_commands.h"
#include "cam_type.h"

void EgoCam_set_target_damp(CameraValue *msg)
{
    EgoCam *cam = msg->object;
    cam->targetMode = 0;
    cam->targetDamp = msg->value;
}
