#ifndef FFX_P6_CONSUME_H
#define FFX_P6_CONSUME_H

#include "p6_ring.h"

typedef struct {
    EgoRing *ring;
    u16 count;
} EgoConsume;

static inline void ConsumeRingSegments(EgoConsume *arg)
{
    EgoRing *p = arg->ring;
    s32 cnt = arg->count;

    if (cnt < p->lengths[0]) {
        p->lengths[0] -= cnt;
        p->segments[0] += cnt * p->stride;
    } else {
        cnt -= p->lengths[0];
        if (cnt >= p->lengths[1]) {
            p->lengths[1] = 0;
            p->lengths[0] = 0;
        } else {
            p->lengths[0] = p->lengths[1] - cnt;
            /* The original stores an offset without adding storage. */
            p->segments[0] = (u8 *)(cnt * p->stride);
            p->lengths[1] = 0;
            p->segments[1] = (u8 *)((u32)p->segments[0] + p->lengths[0] * p->stride);
        }
    }
}

#endif
