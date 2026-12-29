#ifndef OVERLAYS_TYPES_ROTOBJ_H
#define OVERLAYS_TYPES_ROTOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    s32 z;
} RotObj;

#endif
