#include "ego_cam_state.h"

typedef struct {
    EgoCam *cam;
    float damp;
} EgoCamDamp;

void EgoCam_set_target_damp(EgoCamDamp *arg)
{
    EgoCam *cam = arg->cam;

    cam->targetMode = 0;
    cam->targetDamp = arg->damp;
}
