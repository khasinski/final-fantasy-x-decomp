#include "../../trail_ring.h"

void func_01B08310(TrailQuery *a2)
{
    TrailRing *a1 = a2->ring;
    u8 *buf = a1->buf;

    a2->points[0] = buf + a1->tail * a1->stride;
    if (a1->max < (u16)(a1->tail + a1->count)) {
        a2->count[0] = a1->max - a1->tail;
        a2->count[1] = a1->count - a2->count[0];
        a2->points[1] = buf;
    } else {
        a2->count[0] = a1->count;
        a2->count[1] = 0;
        a2->points[1] = buf + a1->count * a1->stride;
    }
}
