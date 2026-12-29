#ifndef OVERLAYS_TYPES_OVLCOLORFADE_H
#define OVERLAYS_TYPES_OVLCOLORFADE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    float r0, g0, b0;
    float r1, g1, b1;
    int t0, d0, t1, d1, id, d2;
    unsigned short flags;
} OvlColorFade;

#endif
