#ifndef FFX_EGO_TRW_GD_HIT_H
#define FFX_EGO_TRW_GD_HIT_H

#include "shared/ego/effect_scheduler.h"

/* Velocity of a thrown object. Moves its parent, an EgoVec, and bounces it off the ground. */
typedef struct EgoTrwGdHit {
    EgoVec base;
    float bounce;               /* 0x30 vertical part of the speed left after the ground; set by the scene */
    float friction;             /* 0x34 the same for the horizontal part */
    float gravity;              /* 0x38 */
    float ground;               /* 0x3C height of the ground */
    float flightTime;           /* 0x40 visits until the target */
    u16 bounceCount;            /* 0x44 */
    u16 ticks;                  /* 0x46 */
    u16 arrived;                /* 0x48 */
} EgoTrwGdHit;

/* Message of EgoTrwGdHit_init: throws `parent` at `target`. */
typedef struct EgoTrwGdHitInit {
    EgoTrwGdHit *obj;
    EgoVec *parent;
    EgoFloat4 *target;
    float ground;
    float gravity;
    int pickLater;              /* 0x14 the later of the two solutions */
    float minTime;              /* 0x18 the flight takes longer than this; if none of the start speeds fits, flightTime is 1 */
    float *speed;               /* 0x1C receives the vertical start speed */
} EgoTrwGdHitInit;

#if defined(__R5900__)
typedef char EgoTrwGdHitLayout[
    sizeof(EgoTrwGdHit) == 0x50 && offsetof(EgoTrwGdHit, flightTime) == 0x40 &&
    offsetof(EgoTrwGdHit, arrived) == 0x48 && sizeof(EgoTrwGdHitInit) == 0x20 ? 1 : -1];
#endif

#endif
