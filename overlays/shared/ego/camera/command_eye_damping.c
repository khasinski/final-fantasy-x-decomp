#include "shared/camera/camera_commands.h"
#include "cam_type.h"

void EgoCam_set_eye_damp(CameraValue *msg)
{
    EgoCam *cam = msg->object;
    cam->eyeMode = 0;
    cam->eyeDamp = msg->value;
}
