#include "shared/ego/camera/camera_types.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

/* Arguments of EgoCam_init_no_pause, see shared/ego/camera/camera.h. */
typedef struct {
    EgoCam *cam;
    EgoNode *parent;
    float depth;
} EgoCamInit;

extern EgoClass g_ego_cam_class; /* EgoCam */
extern int MsEffectCameraGet(int, u32, int);
extern int MsCameraResetMove(int, int);

int EgoCam_init_no_pause(EgoCamInit *arg)
{
    EgoCam *cam = arg->cam;

    EgoAttachNode(&cam->node, arg->parent, &g_ego_cam_class);
    OVL_CAMERA_RESET(&cam->eye);
    cam->targetSource = 0;
    cam->eyeSource = 0;
    cam->flags = 0;
    cam->baseRoll = 0.0f;
    cam->roll = 0.0f;
    cam->offsetMode = 0;
    cam->depthMode = 0;
    cam->id = MsEffectCameraGet(1, 0, 7);
    cam->originalDepth = MsCameraGetScrDpt();
    cam->depth = arg->depth;
    cam->rampEnd.w = cam->depth;
    cam->rampLeft.w = 0.0f;
    MsCameraResetMove(cam->id, 0);
    return MsCameraResetMove(cam->id, 1);
}
