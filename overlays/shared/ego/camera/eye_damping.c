#include "camera_types.h"

typedef struct {
    EgoCam *cam;
    float damp;
} EgoCamDamp;

void EgoCam_set_eye_damp(EgoCamDamp *msg)
{
    EgoCam *cam = msg->cam;

    cam->eyeMode = 0;
    cam->eyeDamp = msg->damp;
}
