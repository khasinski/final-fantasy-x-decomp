#ifndef OVERLAYS_TYPES_UVOUT_H
#define OVERLAYS_TYPES_UVOUT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    float u;
    float v;
    float p2;
    float p3;
} UvOut;

#endif
