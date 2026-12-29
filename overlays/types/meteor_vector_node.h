#ifndef OVERLAYS_TYPES_VECTORNODE_09621_H
#define OVERLAYS_TYPES_VECTORNODE_09621_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode_09621;

#endif
