#include "p6_ring.h"

static inline void ReserveRing(EgoReservation *a)
{
    EgoRing *o = a->ring;
    u16 n = a->count;
    u16 widx;
    u16 end;

#ifdef P6_FULL_WRAP
    u32 capacity = o->capacity;
#define P6_CAPACITY ((u16)capacity)
#else
#define P6_CAPACITY (o->capacity)
#endif

    if (n > P6_CAPACITY) {
        a->lengths[0] = 0;
        return;
    }

    widx = o->writeIndex;
    /* DEBT(ORDER): Read the write index before loading stride and storage. */
    __asm__("" : "+r"(widx));
    {
        u32 st = o->stride;
        /* DEBT(REG): Keep storage in v1 while computing the first output address. */
        register u8 *bs __asm__("$3") = o->storage;
        a->segments[0] = bs + widx * st;
    }
    end = widx + n;

    if (end <= P6_CAPACITY) {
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
        u32 tail = capacity - widx;
        u8 *storage = o->storage;
        a->lengths[0] = tail;
        a->segments[1] = storage;
        a->lengths[1] = o->capacity - tail;
#else
        u16 tail = o->capacity - widx;
        u16 head = n - (o->capacity - widx);
        a->lengths[0] = tail;
        a->lengths[1] = head;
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

    {
        u32 r0 = o->readIndex;
        u32 stride2 = o->stride;
        u8 *base2 = o->storage;
        /* DEBT(REG): Pass the truncated read end in a3 to the wrap comparison. */
        register u32 sum16 __asm__("$7");
        /* DEBT(REG): Use a0 for the wrap condition before splitting the segments. */
        register int cmp __asm__("$4");
        /* DEBT(REG): Truncate the index sum in v0 before comparing against capacity. */
        register u16 tmp __asm__("$2");
        o->segments[0] = base2 + r0 * stride2;
        tmp = o->readIndex + o->usedCount;
        sum16 = tmp;
        cmp = ((u16)sum16 > o->capacity);
        if (cmp) {
            o->lengths[0] = o->capacity - o->readIndex;
            o->lengths[1] = o->usedCount - (o->capacity - o->readIndex);
            o->segments[1] = base2;
        } else {
            o->lengths[0] = o->usedCount;
            o->lengths[1] = 0;
            o->segments[1] = o->usedCount * stride2 + base2;
        }
    }
}

#undef P6_CAPACITY
