#ifndef OVERLAYS_TYPES_OVL09114VECNODE1280_H
#define OVERLAYS_TYPES_OVL09114VECNODE1280_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Ovl09114VecNode1280 {
    Ovl09114Vtbl1280 *vtbl;
    u8 pad4[0x1C];
    float vec20[4];
} Ovl09114VecNode1280;

#endif
