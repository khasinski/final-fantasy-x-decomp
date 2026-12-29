#ifndef OVERLAYS_TYPES_DATA880_H
#define OVERLAYS_TYPES_DATA880_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    u32 w20;
    u32 w24;
    u32 w28;
} Data880;

#endif
