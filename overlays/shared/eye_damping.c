#include "camera_types.h"

typedef struct {
    EgoCam *cam;
    float damp;
} EgoCamDamp;

void EgoCam_set_eye_damp(EgoCamDamp *arg)
{
    EgoCam *cam = arg->cam;

    cam->eyeMode = 0;
    cam->eyeDamp = arg->damp;
}
