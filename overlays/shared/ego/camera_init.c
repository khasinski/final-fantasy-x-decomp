#include "shared/camera/camera_commands.h"
#include "shared/ego/camera/cam_type.h"
#include "shared/ego/node/attach.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

extern EgoClass g_ego_cam_class; /* EgoCam */
extern int MsEffectCameraGet(int, int, int);
extern void MsBattleSpecialCameraPause(int);
extern int MsCameraResetMove(s32, int);

void EgoCam_start_depth_ramp(CameraRange *a)
{
    EgoCam *cam = a->object;
    if (a->mode < 2) {
        float cur = cam->depth;
        float end;
        cam->rampLeft.w = 1.0f;
        cam->rampRate.w = a->rate;
        end = a->distance;
        cam->rampEnd.w = end;
        cam->rampDelta.w = cur - end;
        cam->depthMode = a->mode;
    }
}

void EgoCam_set_flag(CameraFlag *a)
{
    EgoCam *cam = a->object;
    if (a->set != 0) {
        cam->flags |= (1 << a->shift);
    } else {
        cam->flags &= ~(1 << a->shift);
    }
}

int EgoCam_init(CameraInit *a)
{
    EgoCam *n = a->object;
    EgoNode *p = a->parent;
    EgoFloat4 *v;
    float f;

    EgoAttachNode(&n->node, p, &g_ego_cam_class);

    v = &n->eye;
    OVL_CAMERA_RESET(v);

    n->targetSource = 0;
    n->eyeSource = 0;
    n->flags = 0;
    n->baseRoll = 0;
    n->roll = 0;
    n->offsetMode = 0;
    n->depthMode = 0;
    n->id = MsEffectCameraGet(1, 0, 7);
    n->originalDepth = MsCameraGetScrDpt();
    f = a->distance;
    n->rampLeft.w = 0.0f;
    n->rampEnd.w = n->depth = f;
    MsBattleSpecialCameraPause(1);
    MsCameraResetMove(n->id, 0);
    return MsCameraResetMove(n->id, 1);
}
