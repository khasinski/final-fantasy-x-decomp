#include "camera_types.h"

typedef struct {
    EgoCam *cam;
    EgoVec *source;
} EgoCamSource;

void EgoCam_set_eye_src(EgoCamSource *msg)
{
    EgoCam *cam = msg->cam;

    if (msg->source != 0) {
        cam->eyeSource = msg->source;
    } else {
        cam->eyeSource = 0;
    }
}

void EgoCam_set_target_src(EgoCamSource *msg)
{
    EgoCam *cam = msg->cam;

    if (msg->source != 0) {
        cam->targetSource = msg->source;
    } else {
        cam->targetSource = 0;
    }
}
