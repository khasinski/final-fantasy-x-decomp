#ifndef OVERLAYS_TYPES_SUB720_H
#define OVERLAYS_TYPES_SUB720_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    float vecD0[4];
} Sub720;

#endif
