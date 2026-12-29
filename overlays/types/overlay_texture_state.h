#ifndef OVERLAYS_TYPES_OBJ5D38_H
#define OVERLAYS_TYPES_OBJ5D38_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x60];
    int f60;
    int f64;
    u8 pad68[0x3C];
    u16 fA4;
    u16 fA6;
} Obj5D38;

#endif
