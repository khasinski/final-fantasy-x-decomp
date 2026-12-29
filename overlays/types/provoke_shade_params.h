#ifndef OVERLAYS_TYPES_OVLPARAM_H
#define OVERLAYS_TYPES_OVLPARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    float f00;
    float f04;
    float f08;
    u8 pad0C[0x0C];
    int w18;
    int w1C;
    int w20;
    int w24;
    int w28;
} OvlParam;

#endif
