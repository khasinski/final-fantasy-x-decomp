#ifndef FFX_PAIRED_SCENE_H
#define FFX_PAIRED_SCENE_H

#include "shared/color/color_track.h"
#include "shared/character/mesh_pose.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_pose.h"
#include "shared/particle/trail/ribbon.h"
#include "shared/draw/screen/screen_projection.h"

typedef struct {
    float m0[4][4], m1[4][4];       /* of the upper and of the lower half */
    float rot[3], deceleration;
    float drot[3], speed;
    void *upperMesh, *lowerMesh;    /* 0xA0: the two halves, see zanmato_slice_target_mesh */
    void *vertices;                 /* 0xA8: of both */
    float planeY, height;
    int alpha, delay, fadeDelay, fadeFrames, mode;
    u32 padC8[2];
} ReflectionItem;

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
