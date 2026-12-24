#ifndef FFX_SCENE_OBJECTS_H
#define FFX_SCENE_OBJECTS_H

#include "common.h"
#include "ffx/types.h"

/* Battle character of a scene, filled by scene_actor_init_from_chr. */
typedef struct SceneActor {
    int id;                     /* 0x00 */
    struct Chr *handle;         /* 0x04 */
    int motion, endFrame;       /* 0x08 */
    int frame;                  /* 0x10 */
    s16 battleYaw, yaw;         /* 0x14 */
    u16 phase, age;             /* 0x18 */
    float width, height;        /* 0x1C */
    float baseScale;            /* 0x24 */
    float scale;                /* 0x28 current scale of the matrix */
    u8 pad2C[4];
    union {
        float pos[4];
        u_long128 quad;
    } battlePos;                /* 0x30 */
    union {
        float pos[4];
        u_long128 quad;
    } position;                 /* 0x40 */
    float battleMtx[16];        /* 0x50 */
    union {
        u_long128 q[4];
        float f[16];
    } mtx;                      /* 0x90 */
} SceneActor;

typedef struct {
    u8 pad00[0x80];
    void *used;
    u8 pad84[4];
    u16 age;
    u8 pad8A[0x26];
} SceneSprite;

typedef struct {
    u8 pad00[0x20];
    int active;
    u8 pad24[0x1C];
} SceneSlot64;

typedef struct {
    float pos[4], vel[3], acc[3];
    ShapeAnimation *animation;
    int inViewSpace;            /* 0x2C pos is a camera-space position: no rotation, no camera matrix */
    void *cb;
    float scale, scaleVel, scaleAcc;
    s16 rotation, pad42;
    u32 color;
    s16 timer, frame;
    u8 pad4C[4];
} SceneSlot80;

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

#if defined(__R5900__)
typedef char SceneObjectsLayout[
    sizeof(SceneCurve) == 0xB0 && offsetof(SceneCurve, frame) == 0x88 && sizeof(LineTrail) == 0x40 ? 1 : -1];
#endif

#endif
