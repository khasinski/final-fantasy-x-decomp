#ifndef FFX_TRAIL_RING_H
#define FFX_TRAIL_RING_H

#include "shared/ego/node/node.h"

typedef struct {
    EgoNode node;
    u8 *buf;
    s16 max;
    u16 stride;
    u16 head;
    u16 count;
    u16 tail;
} TrailRing;

/* Read spans start at tail and continue from the buffer base on wrap. */
typedef struct {
    TrailRing *ring;
    u16 count[2];
    u8 *points[2];
} TrailQuery;

/* A write can wrap into a second span. The first pointer is at +0x0C. */
typedef struct {
    TrailRing *ring;
    u16 requested;
    u16 count[2];
    u16 pad0A;
    u8 *points[2];
} TrailReservation;

#endif
