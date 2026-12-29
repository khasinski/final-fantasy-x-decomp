#ifndef OVL_09522_JECHT_BOMBER_H
#define OVL_09522_JECHT_BOMBER_H

#include "shared/ego/task_and_control_init.h"

/* Jecht Bomber: the hit presses the target flat, it springs back a little and recovers. */
typedef struct JechtBomberHit {
    EgoTask task;
    u32 state;                  /* 0x018 */
    u32 motionState;            /* 0x01C */
    int timer;                  /* 0x020 */
    int shakeFrames;            /* 0x024 */
    int shakeCount;             /* 0x028 */
    float height;               /* 0x02C of the target */
    float stretch;              /* 0x030 1: unchanged */
    float groundY;              /* 0x034 */
    float baseScaleY;           /* 0x038 */
    float pressSpeed;           /* 0x03C */
    EgoChr *target;             /* 0x040 */
    EgoVec scale;               /* 0x050 */
    EgoVec position;            /* 0x080 */
    EgoIVec rotation;           /* 0x0B0 */
    EgoStdMat transform;        /* 0x0E0 */
} JechtBomberHit;

extern void jecht_bomber_hit_start(JechtBomberHit *hit, EgoChr *target);

#endif
