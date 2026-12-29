#ifndef OVERLAYS_TYPES_TARGETS_H
#define OVERLAYS_TYPES_TARGETS_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad[0x20];
    struct {
        u8 node[0xA0];
    } entry[8];
    int count;
} Targets;

#endif
