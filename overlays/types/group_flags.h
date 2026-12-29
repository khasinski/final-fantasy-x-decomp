#ifndef OVERLAYS_TYPES_FLAGOBJ_H
#define OVERLAYS_TYPES_FLAGOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct FlagObj {
    u8 pad00[0x1B];
    u8 b1B;
} FlagObj;

#endif
