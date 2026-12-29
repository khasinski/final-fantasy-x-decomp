#ifndef OVERLAYS_TYPES_SPRQWORD_H
#define OVERLAYS_TYPES_SPRQWORD_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} SprQword;

#endif
