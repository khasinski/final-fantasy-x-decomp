#ifndef OVL_09537_FIRE_FURY_H
#define OVL_09537_FIRE_FURY_H

#include "shared/ego/task_and_control_init.h"

/* Fire Fury: four explosions around the target, one after the other. */
typedef struct FireFuryBurst {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart parts[4];         /* 0x020 */
    EgoVec positions[4];        /* 0x420 */
    EgoVec scales[4];           /* 0x4E0 */
    EgoVec center;              /* 0x5A0 */
    EgoStdMat transforms[4];    /* 0x5D0 */
    float time;                 /* 0xB10 seconds */
    float size;                 /* 0xB14 */
    int index;                  /* 0xB18 next explosion */
    int state;                  /* 0xB1C 255: free */
    EgoChr *target;             /* 0xB20 */
    EgoSe se;                   /* 0xB24 */
} FireFuryBurst;

extern int g_caster_id;
extern EgoStdMat g_root_mat;         /* world */
extern EgoNode g_scene_root;           /* parent of the transforms */

extern void fire_fury_burst_task(EgoTaskCall *call);

#endif
