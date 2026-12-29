#ifndef OVERLAYS_TYPES_ELEM3900_H
#define OVERLAYS_TYPES_ELEM3900_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    u8 f10[0x10];
    u8 f20[0x80];
} Elem3900;

#endif
