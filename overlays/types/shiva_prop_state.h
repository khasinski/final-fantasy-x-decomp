#ifndef OVERLAYS_TYPES_STATEB48_H
#define OVERLAYS_TYPES_STATEB48_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    int wC4;
    int wC8;
} StateB48;

#endif
