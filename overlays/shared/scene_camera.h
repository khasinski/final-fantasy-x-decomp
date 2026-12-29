#ifndef FFX_SCENE_CAMERA_H
#define FFX_SCENE_CAMERA_H

#include "common.h"

typedef struct {
    float x, y, z;
} CameraPoint;

/* Modes 3 and 4 sample a path. Modes 5 and 6 also refer to the
 * opposite endpoint of the view direction. */
typedef struct {
    float value[4], target[4];
    CameraPoint *points;
    float *otherEndpoint;
    float *curve;
    float phase, step;
    int remaining;
    int count;
    int mode;
} CameraTrack;

typedef struct {
    float *values;
    /* Mode 1 stores the angle difference and endpoints. Mode 2
     * reuses the first two floats for spline phase and step. */
    float phase, step, end;
    int remaining;
    int count;
    int mode;
} CameraRoll;

typedef struct {
    float *values;
    float *curve;
    float phase, step;
    int pad10;
    int remaining;
    int count;
    int mode;
} CameraDepth;

typedef struct {
    float eyeAmplitude, refAmplitude;
    int eyeSamples, refSamples;
} CameraShake;

typedef struct {
    float transform[4][4];
    float transpose[4][4];
    float pitch, yaw, roll;   /* 0x080 */
    u8 pad8C[4];
    float eye[4], ref[4];     /* 0x090 */
    CameraTrack eyeTrack;     /* 0x0B0 */
    CameraTrack refTrack;     /* 0x0F0 */
    CameraRoll rollTrack;     /* 0x130 */
    CameraDepth depthTrack;   /* 0x14C */
    CameraShake shake;        /* 0x16C */
    float dist, screenDepth;
    int active;               /* 0x184 */
    u8 mode;
    s8 targetSelect;
    s8 useMatrix;
    u8 pad18B;
    s16 frame;                /* 0x18C */
    s16 pad18E;
} SceneCamera;

#endif
