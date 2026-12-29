#include "camera_commands.h"
#include "shared/ego/camera/cam_type.h"

void EgoCam_set_target_damp(CameraValue *a)
{
    EgoCam *cam = a->object;
    cam->targetMode = 0;
    cam->targetDamp = a->value;
}
