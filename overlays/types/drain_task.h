#ifndef OVERLAYS_TYPES_OVLTASKOBJ_H
#define OVERLAYS_TYPES_OVLTASKOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x14];
    void *w14;
    unsigned char b18;
} OvlTaskObj;

#endif
