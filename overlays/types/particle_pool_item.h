#ifndef OVERLAYS_TYPES_OVLPOOLITEM_H
#define OVERLAYS_TYPES_OVLPOOLITEM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    unsigned char pad0[0x124];
    unsigned short flags;
    unsigned char pad126[0x0A];
    int used;
    unsigned char pad134[0x0C];
} OvlPoolItem;

#endif
