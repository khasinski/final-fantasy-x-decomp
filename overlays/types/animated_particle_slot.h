#ifndef OVERLAYS_TYPES_POOLSLOT_H
#define OVERLAYS_TYPES_POOLSLOT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x40];
    float f40;
    u8 pad44[0x4];
    int w48;
    u8 pad4c[0x8];
    int w54;
    int w58;
    u8 pad5c[0x4];
    int w60;
    u32 w64;
    u32 w68;
    int active;
    short h70;
    u8 pad72[0xE];
} PoolSlot;

#endif
