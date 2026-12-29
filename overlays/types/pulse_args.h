#ifndef OVERLAYS_TYPES_PULSEARGS_H
#define OVERLAYS_TYPES_PULSEARGS_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;

#endif
