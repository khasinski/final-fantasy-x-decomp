#ifndef OVERLAYS_TYPES_OVLITEM_H
#define OVERLAYS_TYPES_OVLITEM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x54];
    int w54;
    u8 pad58[0x48];
} OvlItem;

#endif
