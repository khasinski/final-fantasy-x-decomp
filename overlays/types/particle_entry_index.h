#ifndef OVERLAYS_TYPES_OVLARG_H
#define OVERLAYS_TYPES_OVLARG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x2C];
    int idx;
} OvlArg;

#endif
