#ifndef OVERLAYS_TYPES_PARTITEM_H
#define OVERLAYS_TYPES_PARTITEM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x10];
    float pos[4];
    float vel[4];
    int max_life;
    int life;
    int flags;
    u8 pad3c[0x34];
    float scale;
    float rot;
    int rgb[3];
} PartItem;

#endif
