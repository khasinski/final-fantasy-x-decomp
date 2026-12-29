#ifndef FFX_SPIN_ANGLE_H
#define FFX_SPIN_ANGLE_H

#include "shared/ego/effect_scheduler.h"

/* Angles `angle` + `offset`; on every frame `damping` scales the offset, so they come to rest at `angle`. */
typedef struct {
    EgoIVec base;
    s32 angle[3];               /* 0x30 */
    s32 offset[3];              /* 0x3C */
    float damping;              /* 0x48 */
} EgoSpinAng;

#endif
