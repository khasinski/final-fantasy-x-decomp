#include "shared/camera/camera_types.h"

typedef struct {
    EgoCam *cam;
    EgoVec *source;
} EgoCamSource;

void EgoCam_set_eye_src(EgoCamSource *arg)
{
    EgoCam *cam = arg->cam;

    if (arg->source != 0) {
        cam->eyeSource = arg->source;
    } else {
        cam->eyeSource = 0;
    }
}

void EgoCam_set_target_src(EgoCamSource *arg)
{
    EgoCam *cam = arg->cam;

    if (arg->source != 0) {
        cam->targetSource = arg->source;
    } else {
        cam->targetSource = 0;
    }
}
