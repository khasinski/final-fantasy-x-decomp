#ifndef OVERLAYS_TYPES_NODEOBJ_H
#define OVERLAYS_TYPES_NODEOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct NodeObj {
    u8 pad00[0x14C];
    u8 b14C;
} NodeObj;

#endif
