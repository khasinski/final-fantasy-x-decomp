#include "shared/ego/camera/camera_types.h"
#include "shared/battle/resident_api.h"

/* Arguments of EgoCam_start_depth_ramp_apply, see shared/ego/camera/camera.h. */
typedef struct {
    EgoCam *cam;
    float depth, rate;
    u32 mode;
} EgoCamDepthRamp;

static __inline__ EgoCam *ego_cam_apply_depth(EgoCam *cam)
{
    MsCameraSetScrDpt(cam->id, cam->depth);
    return cam;
}

void EgoCam_start_depth_ramp_apply(EgoCamDepthRamp *arg)
{
    EgoCam *cam = arg->cam;

    if (arg->mode < 2) {
        cam->rampLeft.w = 1.0f;
        cam->rampRate.w = arg->rate;
        cam->rampEnd.w = arg->depth;
        cam->rampDelta.w = cam->depth - cam->rampEnd.w;
        cam->depthMode = arg->mode;
        ego_cam_apply_depth(cam);
    }
}
