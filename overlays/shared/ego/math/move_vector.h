#ifndef FFX_MOVE_VECTOR_H
#define FFX_MOVE_VECTOR_H

#include "shared/ego/effect_scheduler.h"

/* Point on the way from `from` to `target`. On every frame the acceleration goes to the speed, the speed to the
 * progress, and the ratio of the way is progress * progress * frames. */
typedef struct EgoMoveVec {
    EgoVec base;
    EgoFloat4 from;             /* 0x30 */
    EgoVec *target;             /* 0x40 */
    float ratio;                /* 0x44 */
    float progress;             /* 0x48 */
    float speed;                /* 0x4C */
    float acceleration;         /* 0x50 */
    float frames;               /* 0x54 */
} EgoMoveVec;

typedef struct {
    EgoMoveVec *move;
    EgoVec *target;
} EgoMoveVecRebind;

typedef struct {
    EgoMoveVec *move;
    EgoNode *parent;
    EgoVec *target;
} EgoMoveVecInit;

#endif
