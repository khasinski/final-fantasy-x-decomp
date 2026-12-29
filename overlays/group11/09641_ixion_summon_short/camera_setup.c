#include "shared/camera/camera_commands.h"
#include "shared/ego/camera/cam_type.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

extern EgoClass g_ego_cam_class; /* EgoCam */
extern int MsEffectCameraGet(int, u32, int);
extern void MsBattleSpecialCameraPause(int);
extern int MsCameraResetMove(s32, int);

void EgoCam_start_depth_ramp(CameraRange *args)
{
    EgoCam *cam = args->object;
    if (args->mode < 2) {
        float cur = cam->depth;
        float end;
        cam->rampLeft.w = 1.0f;
        cam->rampRate.w = args->rate;
        end = args->distance;
        cam->rampEnd.w = end;
        cam->rampDelta.w = cur - end;
        cam->depthMode = args->mode;
    }
}

void EgoCam_set_flag(CameraFlag *args)
{
    EgoCam *cam = args->object;
    if (args->set != 0) {
        cam->flags |= (1 << args->shift);
    } else {
        cam->flags &= ~(1 << args->shift);
    }
}

int EgoCam_init(CameraInit *args)
{
    EgoCam *cam = args->object;
    EgoNode *parent = args->parent;
    EgoFloat4 *eye;
    float depth;

    cam->node.klass = &g_ego_cam_class;
    cam->node.mark = 0xFF;
    cam->node.last = &cam->node;
    cam->node.first = &cam->node;
    cam->node.parent = parent;
    cam->node.pausable = 0;
    if (parent != 0) {
        cam->node.next = parent;
        cam->node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &cam->node;
        } else {
            parent->last->next = &cam->node;
        }
        parent->last = &cam->node;
        parent->count++;
    }

    eye = &cam->eye;
    OVL_CAMERA_RESET(eye);

    cam->targetSource = 0;
    cam->eyeSource = 0;
    cam->flags = 0;
    cam->baseRoll = 0;
    cam->roll = 0;
    cam->offsetMode = 0;
    cam->depthMode = 0;
    cam->id = MsEffectCameraGet(1, 0, 7);
    cam->originalDepth = MsCameraGetScrDpt();
    depth = args->distance;
    cam->depth = depth;
    cam->rampLeft.w = 0.0f;
    cam->rampEnd.w = depth;
    MsBattleSpecialCameraPause(1);
    MsCameraResetMove(cam->id, 0);
    return MsCameraResetMove(cam->id, 1);
}
