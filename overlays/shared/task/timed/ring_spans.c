#include "shared/particle/trail/trail_ring.h"

void EgoRing_get_spans(TrailQuery *query)
{
    TrailRing *ring = query->ring;
    u8 *buf = ring->buf;

    query->points[0] = buf + ring->tail * ring->stride;
    if (ring->max < (u16)(ring->tail + ring->count)) {
        query->count[0] = ring->max - ring->tail;
        query->count[1] = ring->count - query->count[0];
        query->points[1] = buf;
    } else {
        query->count[0] = ring->count;
        query->count[1] = 0;
        query->points[1] = buf + ring->count * ring->stride;
    }
}
