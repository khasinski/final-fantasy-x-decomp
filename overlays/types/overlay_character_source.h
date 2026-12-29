#ifndef OVERLAYS_TYPES_OVLSUB_H
#define OVERLAYS_TYPES_OVLSUB_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x58];
    void *p58;
} OvlSub;

#endif
