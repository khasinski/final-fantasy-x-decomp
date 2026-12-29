#ifndef OVERLAYS_TYPES_F3AWORK_H
#define OVERLAYS_TYPES_F3AWORK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct F3aWork {
    u8 pad00[0x10];
    u_long64 u10;
    u32 u18;
    u32 u1C;
    u8 pad20[0x0C];
    void *p2C;
    u8 pad30[0x1C];
    u8 b4C;
    s8 b4D;
} F3aWork;

#endif
