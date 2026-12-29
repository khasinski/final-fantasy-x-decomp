#include "shared/ego/node/attach.h"

typedef struct {
    EgoRing *ring;
    u16 count;
} EgoRingPop;

/* Takes the oldest `count` elements out of the two parts of the used range. */
void EgoRing_pop_segments(EgoRingPop *arg)
{
    EgoRing *ring = arg->ring;
    int count = arg->count;

    if (count < (int)ring->lengths[0]) {
        ring->lengths[0] -= count;
        ring->segments[0] += count * ring->stride;
    } else {
        count -= ring->lengths[0];
        if (count >= (int)ring->lengths[1]) {
            ring->lengths[1] = 0;
            ring->lengths[0] = 0;
            return;
        }
        ring->lengths[0] = ring->lengths[1] - count;
        ring->lengths[1] = 0;
        /* the start of the storage is missing here: this stores an offset where the other branch has an address */
        ring->segments[0] = (u8 *)(sptr)(count * ring->stride);
        ring->segments[1] = ring->lengths[0] * ring->stride + ring->segments[0];
    }
}
