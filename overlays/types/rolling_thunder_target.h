#ifndef OVERLAYS_TYPES_OVLTARGET_H
#define OVERLAYS_TYPES_OVLTARGET_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[0x54];
    int w54;
} OvlTarget;

#endif
