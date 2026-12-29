#ifndef OVL_09342_TARGET_MOTION_H
#define OVL_09342_TARGET_MOTION_H

#include "shared/motion/motion_sequence.h"

typedef struct {
    float x, y, z, w;
} MotionVector;

typedef struct {
    P8Motion motion;
    MotionVector velocity, acceleration;
    int delay, remaining, target, savedState, done;
    u8 pad54[0x0C];
} TargetMotion_09342;

extern void earthquake_crack_set_all_draw_situation(int a0);

#endif
