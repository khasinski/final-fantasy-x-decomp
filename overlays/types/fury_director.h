#ifndef OVERLAYS_TYPES_OVL9664CTX_H
#define OVERLAYS_TYPES_OVL9664CTX_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[24];
    unsigned int state;
    float probs[8];
    int timer;
    int frame;
    int total;
    int counts[10];
    u8 slots[6][800];
} Ovl9664Ctx;

#endif
