#ifndef OVERLAYS_TYPES_OVL09474WORK_20F0_H
#define OVERLAYS_TYPES_OVL09474WORK_20F0_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC60];
    u_long128 vC60;
    u8 padC70[0x258];
    float fEC8;
} Ovl09474Work_20f0;

#endif
