#ifndef OVL_09559_SCENE_H
#define OVL_09559_SCENE_H

#include "scene_camera.h"
#include "scene_objects.h"

/* A shape that moves along a spline and leaves copies of itself behind. `shape` is null in a free slot. */
typedef struct SceneCurve {
    float points[4][4];
    float tangents[4][4];       /* 0x40 */
    void *shape;                /* 0x80 */
    u8 segments, samples, mode, pad87;
    s16 frame, duration;        /* 0x88 */
    u32 color, colorStep;       /* 0x8C */
    float scale, scaleStep, scaleAccel, spacing; /* 0x94 */
    u8 padA4[12];
} SceneCurve;

typedef union LineTrailPoint {
    float pos[4];
    u_long128 quad;
} LineTrailPoint;

/* Shapes on a line between two points; they run from `start` to `end` in `duration` frames.
 * `shape` is null in a free slot. */
typedef struct LineTrail {
    LineTrailPoint end, start;
    void *shape;                /* 0x20 */
    int count, frame, duration; /* 0x24 */
    u32 color;                  /* 0x30 */
    float scale;                /* 0x34 */
    u8 pad38[8];
} LineTrail;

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
    sizeof(SceneCurve) == 0xB0 && offsetof(SceneCurve, frame) == 0x88 &&
    sizeof(LineTrail) == 0x40 && offsetof(CameraKeyframe, endFrame) == 0x24 ? 1 : -1];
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
