#ifndef OVERLAYS_TYPES_PPOOL_H
#define OVERLAYS_TYPES_PPOOL_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct PPool {
    u8 data[0x70];
} PPool;

#endif
