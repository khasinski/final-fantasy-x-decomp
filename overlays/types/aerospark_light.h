#ifndef OVERLAYS_TYPES_LIGHTOBJ_H
#define OVERLAYS_TYPES_LIGHTOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} LightObj;

#endif
