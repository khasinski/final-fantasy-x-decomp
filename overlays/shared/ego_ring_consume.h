#ifndef FFX_P6_CONSUME_H
#define FFX_P6_CONSUME_H

#include "ego_ring.h"

/* The pop routines advance two spans in bytes. When they cross the wrap
 * boundary, the next offset starts at zero, without the storage address. */
typedef struct {
    EgoTbl table;
    uptr offsets[2];            /* 0x24 shares the width of EgoRing.segments */
    u16 lengths[2];             /* 0x2C, in elements */
} EgoRingOffsets;

typedef struct {
    EgoRingOffsets *ring;
    u16 count;
} EgoConsume;

#if defined(__R5900__)
typedef char EgoRingOffsetsLayout[
    sizeof(EgoRingOffsets) == 0x30 && sizeof(EgoConsume) == 8 &&
    offsetof(EgoRingOffsets, table.stride) == 0x1E &&
    offsetof(EgoRingOffsets, offsets) == offsetof(EgoRing, segments) &&
    offsetof(EgoRingOffsets, lengths) == offsetof(EgoRing, lengths) ? 1 : -1];
#endif

/* Both factors are 16-bit. Compute their product in unsigned bytes. */
static inline u32 EgoRingSpanBytes(u32 count, u32 stride)
{
    return count * stride;
}

static inline void ConsumeRingSegments(EgoConsume *arg)
{
    EgoRingOffsets *p = arg->ring;
    s32 cnt = arg->count;

    if (cnt < p->lengths[0]) {
        p->lengths[0] -= cnt;
        p->offsets[0] += EgoRingSpanBytes(cnt, p->table.stride);
    } else {
        cnt -= p->lengths[0];
        if (cnt >= p->lengths[1]) {
            p->lengths[1] = 0;
            p->lengths[0] = 0;
        } else {
            p->lengths[0] = p->lengths[1] - cnt;
            p->offsets[0] = EgoRingSpanBytes(cnt, p->table.stride);
            p->lengths[1] = 0;
            p->offsets[1] = p->offsets[0] + EgoRingSpanBytes(p->lengths[0], p->table.stride);
        }
    }
}

#endif
