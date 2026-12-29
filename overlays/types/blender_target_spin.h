#ifndef OVERLAYS_TYPES_ELEM90_H
#define OVERLAYS_TYPES_ELEM90_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x30];
    float pos[4];
    float rot[4];
    float base[4];
    float ang[4];
    float off[4];
    float speed;
    int timer;
    u8 pad88[0x08];
} Elem90;

#endif
