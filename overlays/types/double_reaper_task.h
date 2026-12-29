#ifndef OVERLAYS_TYPES_OVL09317A_H
#define OVERLAYS_TYPES_OVL09317A_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x18];
    s32 state18;
    u8 pad1C[0x14];
    s32 w30;
    void *p34;
} Ovl09317A;

#endif
