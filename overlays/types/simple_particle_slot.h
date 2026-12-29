#ifndef OVERLAYS_TYPES_OVLPOOLPART_H
#define OVERLAYS_TYPES_OVLPOOLPART_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x40];
    u32 w40;
    u32 w44;
    u32 w48;
    int active;
    s16 h50;
    u8 pad52[0x0E];
} OvlPoolPart;

#endif
