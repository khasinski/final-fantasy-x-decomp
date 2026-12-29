#ifndef FFX_09621_EGO_CAM_STATE_H
#define FFX_09621_EGO_CAM_STATE_H

#include "shared/ego/effect_scheduler.h"

/* Camera of an effect with all members, for the functions of the object itself. The scenes use the short form in
 * camera.h; both cannot be included together. */
typedef struct EgoCam {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 eye;              /* 0x020 */
    EgoFloat4 eyeGoal;          /* 0x030 copied from eyeSource */
    EgoFloat4 target;           /* 0x040 */
    EgoFloat4 targetGoal;       /* 0x050 copied from targetSource */
    float eyeDamp, targetDamp;  /* 0x060 share of the distance to the goal that is left after a frame */
    float depth;                /* 0x068 of the projection plane */
    float originalDepth;        /* 0x06C */
    float angleLeft[3];         /* 0x070 share of `angles` still to turn, negative: other direction */
    float roll;                 /* 0x07C */
    float angleRate[3];         /* 0x080 */
    float baseRoll;             /* 0x08C */
    s16 angles[6];              /* 0x090 */
    s16 depthMode;              /* 0x09C 0: ramp of the depth */
    u8 pad9E[2];
    EgoFloat4 distance;         /* 0x0A0 from the eye to targetGoal, before the rotation */
    EgoFloat4 screenOffset;     /* 0x0B0 */
    /* rampEnd + rampDelta * rampLeft; xyz: screen offset, w: depth */
    EgoFloat4 rampEnd;          /* 0x0C0 */
    EgoFloat4 rampDelta;        /* 0x0D0 */
    EgoFloat4 rampLeft;         /* 0x0E0 multiplied by rampRate every frame */
    EgoFloat4 rampRate;         /* 0x0F0 */
    EgoFloat4 moveEnd;          /* 0x100 of the linear motion of the eye */
    EgoFloat4 moveDelta;        /* 0x110 */
    float moveLeft, moveTime;   /* 0x120 seconds */
    EgoVec *eyeSource;          /* 0x128 */
    EgoVec *targetSource;       /* 0x12C */
    u32 flags;                  /* 0x130 */
    int id;                     /* 0x134 of the battle camera */
    u8 angleMode;               /* 0x138 0: angleRate is a factor, 1: a difference */
    u8 targetMode;              /* 0x139 0: damped */
    u8 eyeMode;                 /* 0x13A 0: damped, 1: linear motion */
    u8 offsetMode;              /* 0x13B */
    u8 pad13C[4];
} EgoCam;

#if defined(__R5900__)
typedef char EgoCamLayout[
    offsetof(EgoCam, angles) == 0x90 && offsetof(EgoCam, rampRate) == 0xF0 &&
    offsetof(EgoCam, id) == 0x134 && sizeof(EgoCam) == 0x140 ? 1 : -1];
#endif

#endif
