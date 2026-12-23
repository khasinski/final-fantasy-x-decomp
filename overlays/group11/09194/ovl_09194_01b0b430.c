#include "../../trail_ring.h"

void EgoRing_reserve_full_wrap(TrailReservation *request) {
    TrailRing *r = request->ring;
    u16 req = request->requested;
    s32 cap = r->max;
    register TrailRing *t2 __asm__("$10") = r; /* DEBT(REG): Retain the ring in t2 across span allocation for the count update. */
    u16 cap_u;
    u16 head;
    u16 next;
    u8 *buf;

    cap_u = r->max;
    if (cap < req) {
        request->count[0] = 0;
        return;
    }

    head = r->head;
    next = head + req;
    buf = r->buf;
    request->points[0] = buf + head * r->stride;
    if ((s32)next <= cap) {
        request->count[1] = 0;
        request->count[0] = request->requested;
        if ((s32)next == r->max) {
            r->head = 0;
        } else {
            r->head = next;
        }
    } else {
        u32 n1 = cap_u - head;
        request->points[1] = buf;
        request->count[0] = n1;
        /* The original reports the rest of the capacity here, even for a shorter request. */
        request->count[1] = (u16)r->max - n1;
        r->head = next - (u16)r->max;
    }

    {
        s32 limit = t2->max;
        u32 count = t2->count;
        s32 space = (s32)count < limit;
        u16 maximum = t2->max;
        if (space) {
            u32 sum = count + request->requested;
            r->count = sum;
            if ((u16)sum > limit) {
                r->count = maximum;
            }
        } else {
            r->tail = r->head;
        }
    }
}
