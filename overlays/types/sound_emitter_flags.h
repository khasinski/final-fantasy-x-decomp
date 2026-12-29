#ifndef OVERLAYS_TYPES_EMITTER_09150_H
#define OVERLAYS_TYPES_EMITTER_09150_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad[0x2c];
    u32 flags;
    u8 pad30[8];
} Emitter_09150;

#endif
