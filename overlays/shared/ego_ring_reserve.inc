#include "ego_ring.h"

/* Hand out the next `count` entries of the ring as one or two segments, then
 * describe the live entries in the same way. */
static inline void ReserveRing(EgoReservation *a)
{
    EgoRing *o = a->ring;
    u16 n = a->count;
    u32 capacity = o->capacity;
    u16 index;                  /* first new entry, later the end of the live entries */
    u16 end;

    if (n > (u16)capacity) {
        a->lengths[0] = 0;
        return;
    }

    index = o->writeIndex;
    a->segments[0] = o->storage + index * o->stride;
    end = index + n;

    if (end <= (u16)capacity) {
        a->lengths[0] = n;
        a->lengths[1] = 0;
        if (end == o->capacity) {
            o->writeIndex = 0;
        } else {
            o->writeIndex = end;
        }
    } else {
#ifdef P6_FULL_WRAP
        /* These versions expose the full head span on wrap, even for
         * a request shorter than the ring capacity. */
        u32 tail = capacity - index;

        a->lengths[0] = tail;
        a->segments[1] = o->storage;
        a->lengths[1] = o->capacity - tail;
#else
        a->lengths[0] = capacity - index;
        a->lengths[1] = n - (capacity - index);
        a->segments[1] = o->storage;
#endif
        o->writeIndex = end - o->capacity;
    }

    if (o->usedCount < o->capacity) {
        o->usedCount += a->count;
        if (o->usedCount > o->capacity) {
            o->usedCount = o->capacity;
        }
    } else {
        o->readIndex = o->writeIndex;
    }

    o->segments[0] = o->storage + o->readIndex * o->stride;
    index = o->readIndex + o->usedCount;
    if (index > o->capacity) {
        o->lengths[0] = o->capacity - o->readIndex;
        o->lengths[1] = o->usedCount - (o->capacity - o->readIndex);
        o->segments[1] = o->storage;
    } else {
        o->lengths[0] = o->usedCount;
        o->lengths[1] = 0;
        o->segments[1] = o->storage + o->usedCount * o->stride;
    }
}
