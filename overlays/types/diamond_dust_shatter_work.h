#ifndef OVERLAYS_TYPES_OVLSTATE_H
#define OVERLAYS_TYPES_OVLSTATE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x9F0];
    float vec9F0[4];
    u8 padA00[0x5870];
    void *task6270;
} OvlState;

#endif
