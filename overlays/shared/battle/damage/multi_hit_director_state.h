#ifndef OVL_9664_TYPES_H
#define OVL_9664_TYPES_H

#include "group11/09615_mighty_guard/effect_messages.h"

typedef struct {
    u8 pad0[32];
    u8 items[8][160];
    int count;
} Ovl9664B10;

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

#endif /* OVL_9664_TYPES_H */
