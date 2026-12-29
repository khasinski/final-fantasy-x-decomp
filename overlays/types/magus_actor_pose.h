#ifndef OVERLAYS_TYPES_SUB130_H
#define OVERLAYS_TYPES_SUB130_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float pos[4];
    u8 padE0[0x50];
} Sub130;

#endif
