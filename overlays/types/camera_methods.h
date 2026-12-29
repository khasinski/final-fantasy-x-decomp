#ifndef OVERLAYS_TYPES_OVL09114VTBL1280_H
#define OVERLAYS_TYPES_OVL09114VTBL1280_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad0[0x1C];
    void (*update)(struct Ovl09114Ctx1280 *);
} Ovl09114Vtbl1280;

#endif
