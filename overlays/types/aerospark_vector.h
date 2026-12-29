#ifndef OVERLAYS_TYPES_VECOBJ_09641_H
#define OVERLAYS_TYPES_VECOBJ_09641_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    float x;
    float y;
    float z;
    float w;
} VecObj_09641;

#endif
