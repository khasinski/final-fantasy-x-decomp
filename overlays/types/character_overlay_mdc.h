#ifndef OVERLAYS_TYPES_OVL09341OBJ_28B0_H
#define OVERLAYS_TYPES_OVL09341OBJ_28B0_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x80];
    u32 w80;
    u32 w84;
    OvlSub *p88;
    u32 w8C;
    void *w90;
    u8 pad94[0x20];
    u16 hB4;
    u16 hB6;
} Ovl09341Obj_28b0;

#endif
