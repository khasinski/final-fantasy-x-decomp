#ifndef OVERLAYS_TYPES_LIGHT9524_H
#define OVERLAYS_TYPES_LIGHT9524_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    LightSlot9524 dir[3];
    LightSlot9524 col[4];
} Light9524;

#endif
