#ifndef FFX_09230_SPIN_VEC_H
#define FFX_09230_SPIN_VEC_H

#include "shared/ego/effect_scheduler.h"

typedef struct EgoSpinVelocity {
    s32 x, y, z;
} EgoSpinVelocity;

/* Angles that turn with `velocity` on every frame; 0x10000 = full turn. */
typedef struct EgoSpinVec {
    EgoIVec base;
    EgoSpinVelocity velocity;       /* 0x30 */
    EgoSpinVelocity acceleration;   /* 0x3C */
} EgoSpinVec;

#endif
