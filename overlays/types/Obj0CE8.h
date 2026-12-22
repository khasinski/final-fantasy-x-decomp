#ifndef OVERLAYS_TYPES_OBJ0CE8_H
#define OVERLAYS_TYPES_OBJ0CE8_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x128];
    void *u128;
    void *u12C;
} Obj0CE8;

#endif
