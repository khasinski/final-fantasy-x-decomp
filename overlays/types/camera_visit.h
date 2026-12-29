#ifndef OVERLAYS_TYPES_OVL09114CTX1280_H
#define OVERLAYS_TYPES_OVL09114CTX1280_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Ovl09114Ctx1280 {
    void *node;
    u8 dirty;
    u8 tick;
    u8 pad6[10];
} Ovl09114Ctx1280;

#endif
