#ifndef OVERLAYS_TYPES_OVLSUB2D0_H
#define OVERLAYS_TYPES_OVLSUB2D0_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    u8 pad1C[0x2B4];
} OvlSub2D0;

#endif
