#ifndef FFX_PAIRED_SCENE_H
#define FFX_PAIRED_SCENE_H

#include "color_track.h"
#include "mesh_pose.h"
#include "p8_effects.h"
#include "ribbon.h"
#include "screen_projection.h"

typedef struct {
    float m0[4][4], m1[4][4];
    float rot[3], deceleration;
    float drot[3], speed;
    void *pA0, *pA4, *pA8;
    float planeY, height;
    int alpha, delay, fadeDelay, fadeFrames, mode;
    u32 padC8[2];
} ReflectionItem;

typedef struct {
    u8 pad00[0xC0];
    float rotation[4], translation[4];
    u8 padE0[0x50];
} ParticlePoseView;

typedef struct {
    union {
        P8PObj objects[10];
        /* The rotation and translation arrays are also passed to vector helpers. */
        ParticlePoseView poses[10];
    } particles;
    union { P8Vec r[4]; float m[4][4]; } transforms[2];          /* 0xBE0 */
    MeshPose poses[2];
    P8Vec origin;
    P8Vec targetPosition;           /* 0xCB0 */
    u8 padCC0[0x10];
    /* The projection records overlap the item array. */
    union {
        ReflectionItem items[17];
        struct {
            u8 padCD0[0x680];
            DelayedRibbon bladeRibbon __attribute__((aligned(16)));   /* 0x1350 */
            ColorTrack flashes[5];      /* 0x1490 */
            P8Fade fades[3];            /* 0x17B0 */
            u8 pad1870[0x10];
            ScreenProjection projections[2];
        } screen;
    } effects;
    P8Task *poseTask, *reflectionTask; /* 0x1B00 */
    float heading;
    float offsetY, offsetZ, angle;
    int spinDelay, spinFrames;
} PairedScene;

typedef struct {
    PairedScene scene;
    int resourceId, mode, cleanedUp, finished;
} Scene9478;

typedef struct {
    PairedScene scene;
    int mode, cleanedUp, finished;
} Scene9654;

#endif
