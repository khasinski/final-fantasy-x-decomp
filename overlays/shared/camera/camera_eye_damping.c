#include "camera_commands.h"
#include "shared/ego/camera/cam_type.h"

void EgoCam_set_eye_damp(CameraValue *a)
{
    EgoCam *cam = a->object;
    cam->eyeMode = 0;
    cam->eyeDamp = a->value;
}
