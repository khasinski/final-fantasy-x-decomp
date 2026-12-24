#ifndef OVL_09645_ANIMA_SUMMON_H
#define OVL_09645_ANIMA_SUMMON_H

/* Objects of the summoning of Anima in 09645. Member names are inferred from their use. */
#include "ego_objects.h"

/* Screen blur of constant strength. */
typedef struct EgdBlur {
    EgoNode node;
    u8 alpha;                   /* 0x1C */
    u8 pad1D[3];
    float scale;                /* 0x20 */
    int flags;                  /* 0x24 */
} EgdBlur;

/* Camera whose eye and target are points in the space of a matrix each. */
typedef struct EgoCamMat {
    EgoStdMat base;             /* 0x000 */
    u8 pad150[0x10];
    EgoStdMat *eyeFrame;        /* 0x160 */
    EgoStdMat *targetFrame;     /* 0x164 */
    u8 pad168[8];
    float damp;                 /* 0x170 */
    int id;                     /* 0x174 */
} EgoCamMat;

/* Work of unused_anima_summon_camera_task. */
typedef struct AnimaCamera {
    EgoTask task;
    float time;                 /* 0x018 seconds */
    float phaseTime;            /* 0x01C seconds */
    u32 frames;                 /* 0x020 */
    u8 pad24[0x0C];
    EgoStdMat casterFrame;      /* 0x030 */
    EgoStdMat frame;            /* 0x180 */
    EgoIVec rotation;           /* 0x2D0 */
    u8 pad300[0x30];
    EgoVec target;              /* 0x330 */
    EgoVec eye;                 /* 0x360 */
    EgdBlur blur;               /* 0x390 */
    u8 pad3B8[8];
    u8 viewport[0x10];          /* 0x3C0 */
} AnimaCamera;

/* Scene of the summoning; the first object is the vector that the light follows. */
typedef struct AnimaScene {
    EgoVec offset;
    u8 pad030[0xB20];
    EgoNdPart part;             /* 0x0B50 */
    EgoStdMat transform;        /* 0x0C50 */
    EgoVec position;            /* 0x0DA0 */
    EgoVec scale;               /* 0x0DD0 */
    u8 padE00[0x1BD0];
    EgoTask task;               /* 0x29D0 */
    u32 state;                  /* 0x29E8 */
    float time;                 /* 0x29EC seconds */
    float phaseTime;            /* 0x29F0 seconds */
    u32 pad29F4;
    s32 frames;                 /* 0x29F8 */
} AnimaScene;

#if defined(__R5900__)
typedef char AnimaSummonLayout[
    offsetof(EgoCamMat, eyeFrame) == 0x160 && offsetof(AnimaCamera, viewport) == 0x3C0 &&
    offsetof(AnimaScene, state) == 0x29E8 ? 1 : -1];
#endif

#endif
