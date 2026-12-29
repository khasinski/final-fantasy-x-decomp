#ifndef FFX_EGO_LOOK_ANG_H
#define FFX_EGO_LOOK_ANG_H

#include "shared/ego/effect_scheduler.h"

/* Turns its parent, an EgoIVec, towards the direction from originPos to targetPos. Its own angles are not used. */
typedef struct EgoLookAng {
    EgoIVec base;
    EgoVec *targetPos;          /* 0x30 */
    EgoVec *originPos;          /* 0x34 */
    s32 angleOffset[3];         /* 0x38 added to the calculated angles; 0x10000 = full turn */
    float rate[3];              /* 0x44 part of the way per visit; EgoLookAng_init leaves it unset */
    u8 flag50;
    u8 flag51;                  /* set by the Energy Ray scenes, not read by the visit */
    u8 flag52;
    u8 pad53[13];
} EgoLookAng;

/* Message of EgoLookAng_init. */
typedef struct EgoLookAngInit {
    EgoLookAng *obj;
    EgoNode *parent;
    EgoVec *target;
    EgoVec *origin;
} EgoLookAngInit;

#if defined(__R5900__)
typedef char EgoLookAngLayout[
    sizeof(EgoLookAng) == 0x60 && offsetof(EgoLookAng, targetPos) == 0x30 &&
    offsetof(EgoLookAng, rate) == 0x44 && offsetof(EgoLookAng, flag52) == 0x52 ? 1 : -1];
#endif

#endif
