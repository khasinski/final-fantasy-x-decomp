#ifndef OVERLAYS_TYPES_OVL9664B10_H
#define OVERLAYS_TYPES_OVL9664B10_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[32];
    u8 items[8][160];
    int count;
} Ovl9664B10;

#endif
