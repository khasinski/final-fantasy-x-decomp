#ifndef OVERLAYS_TYPES_CTX21B0_H
#define OVERLAYS_TYPES_CTX21B0_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[4];
    float pos[4];
    u8 padE0[0x50];
} Ctx21B0;

#endif
