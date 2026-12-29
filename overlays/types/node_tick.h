#ifndef OVERLAYS_TYPES_NODETICK_H
#define OVERLAYS_TYPES_NODETICK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick;

#endif
