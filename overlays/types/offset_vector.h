#ifndef OVERLAYS_TYPES_OFFSETOBJ_H
#define OVERLAYS_TYPES_OFFSETOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct OffsetObj {
    u8 pad00[0x30];
    float v30[3];
} OffsetObj;

#endif
