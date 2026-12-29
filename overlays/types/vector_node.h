#ifndef OVERLAYS_TYPES_VECTORNODE_09150_H
#define OVERLAYS_TYPES_VECTORNODE_09150_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad[0x20];
    float value[4];
} VectorNode_09150;

#endif
