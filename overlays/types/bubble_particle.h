#ifndef OVERLAYS_TYPES_PTOBJ_H
#define OVERLAYS_TYPES_PTOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int active;
    u8 pad04[0x30];
    int w34;
    u8 pad38[0x4C];
    float f84;
    u8 pad88[0x38];
} PtObj;

#endif
