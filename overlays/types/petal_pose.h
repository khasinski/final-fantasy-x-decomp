#ifndef OVERLAYS_TYPES_EFFOBJ_H
#define OVERLAYS_TYPES_EFFOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    u_long128 vD0;
} EffObj;

#endif
