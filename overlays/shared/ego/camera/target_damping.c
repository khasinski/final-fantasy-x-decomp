#include "camera_types.h"

typedef struct {
    EgoCam *cam;
    float damp;
} EgoCamDamp;

void EgoCam_set_target_damp(EgoCamDamp *msg)
{
    EgoCam *cam = msg->cam;

    cam->targetMode = 0;
    cam->targetDamp = msg->damp;
}
