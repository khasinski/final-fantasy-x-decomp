#ifndef FFX_TRAIL_RING_H
#define FFX_TRAIL_RING_H

#include "common.h"

typedef struct {
    u8 pad00[0x1C];
    u8 *buf;
    s16 max;
    u16 stride;
    u16 head;
    u16 count;
    u16 tail;
} TrailRing;

typedef struct {
    TrailRing *ring;
    u16 count[2];
    u8 *points[2];
} TrailQuery;

#endif
