#ifndef OVERLAYS_TYPES_SUB260_H
#define OVERLAYS_TYPES_SUB260_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
} Sub260;

#endif
