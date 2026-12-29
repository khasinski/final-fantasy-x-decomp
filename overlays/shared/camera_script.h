#ifndef OVL_09559_SCENE_H
#define OVL_09559_SCENE_H

#include "shared/camera/scene_camera.h"
#include "scene_objects.h"

/* One view of the camera script. Without `curve` depth goes straight from its first value to the second. */
typedef struct CameraKeyframe {
    CameraPoint *eyePoints;
    int eyeCount;
    CameraPoint *refPoints;     /* 0x08 */
    int refCount;
    float *curve;               /* 0x10 */
    float depth[2];             /* 0x14 */
    float roll[2];              /* 0x1C */
    int endFrame;               /* 0x24 */
} CameraKeyframe;

#if defined(__R5900__)
typedef char SceneLayout[
    offsetof(CameraKeyframe, endFrame) == 0x24 ? 1 : -1];
#endif

extern SceneCurve g_curve_pool[32];
extern LineTrail g_line_trail_pool[512];
extern int g_line_trail_next_index;
extern int g_line_trail_wrap_index;
extern SceneSlot80 g_sprite_pool[256];
extern CameraKeyframe *g_camera_keyframe;
extern int g_camera_keyframe_frames;
extern int g_camera_keyframe_index;

extern int scene_camera_apply_keyframe(CameraKeyframe *);

#endif
