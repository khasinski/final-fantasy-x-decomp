#ifndef OVERLAYS_TYPES_CTX2D40_H
#define OVERLAYS_TYPES_CTX2D40_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[4];
    float pos[4];
} Ctx2D40;

#endif
