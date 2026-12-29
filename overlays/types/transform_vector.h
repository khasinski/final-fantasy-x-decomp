#ifndef OVERLAYS_TYPES_VECOBJ_H
#define OVERLAYS_TYPES_VECOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct VecObj {
    u8 pad00[0x20];
    float v20[4];
} VecObj;

#endif
