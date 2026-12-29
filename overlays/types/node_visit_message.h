#ifndef OVERLAYS_TYPES_NODEFLAGMSG_H
#define OVERLAYS_TYPES_NODEFLAGMSG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct NodeFlagMsg {
    void *node;
    u8 b4;
    u8 b5;
} NodeFlagMsg;

#endif
