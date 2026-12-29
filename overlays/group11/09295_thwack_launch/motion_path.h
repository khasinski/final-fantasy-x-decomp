#ifndef OVL_09295_MOTION_PATH_H
#define OVL_09295_MOTION_PATH_H

#include "shared/motion/motion_sequence.h"

typedef struct {
    P8Motion motion;
    float transform[12];
    float position[4], rotation[4], origin[4];
    float control[4][4];
    float progress, increment, angularVelocity;
    int remaining, delay, target, done;
    u8 padDC[4];
} MotionPath9295;

#endif
