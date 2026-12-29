#ifndef OVERLAYS_TYPES_PARTOBJ_H
#define OVERLAYS_TYPES_PARTOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x68];
    float f68;
} PartObj;

#endif
