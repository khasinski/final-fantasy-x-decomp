#ifndef FFX_PENANCE_ACTOR_H
#define FFX_PENANCE_ACTOR_H

#include "common.h"

/* A character of the scenes of Penance (09748, 09751; first part of the caster of 09752) */
typedef struct PenanceActor {
    int id;             /* 0x00 */
    struct Chr *handle; /* 0x04 */
    int motion;         /* 0x08 */
    int endFrame;       /* 0x0C: last frame of the motion */
    int frame;          /* 0x10: since the start of the motion */
    s16 battleYaw, yaw; /* 0x14 */
} PenanceActor;

#endif
