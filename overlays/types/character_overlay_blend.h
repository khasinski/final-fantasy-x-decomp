#ifndef OVERLAYS_TYPES_OBJ4908_H
#define OVERLAYS_TYPES_OBJ4908_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x8C];
    float f8C;
    float f90;
    int w94;
    u8 pad98[0x08];
    u16 hA0;
    u16 hA2;
    u16 hA4;
    u16 hA6;
    u16 hA8;
    u16 hAA;
    u8 bAC;
} Obj4908;

#endif
