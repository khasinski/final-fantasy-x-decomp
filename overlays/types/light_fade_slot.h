#ifndef OVERLAYS_TYPES_LIGHTSLOT9524_H
#define OVERLAYS_TYPES_LIGHTSLOT9524_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    float cur[4];
    float start[4];
    float end[4];
    int timer;
    int duration;
    u8 pad38[0x8];
} LightSlot9524;

#endif
