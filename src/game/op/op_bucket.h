#ifndef FFX_OP_BUCKET_H
#define FFX_OP_BUCKET_H

/* OpChain10 with a typed next. The order of the two stores in OP_BUCKET_APPEND depends on it. */
typedef struct OpBucket10 {
    u32 tag;
    struct OpBucket10 *next;
    struct OpBucket10 *last;
    u32 pad;
} OpBucket10;

/* Makes a packet the newest one of its bucket. */
#define OP_BUCKET_APPEND(bucket, packet) \
    do { \
        (packet)->next = (bucket) + 1; \
        (bucket)->last = (packet); \
    } while (0)

static inline void link_ordered_packet(OpChain10 *pkt_, int priority, OpChain10 *table, int limit)
{
    /* DEBT(REG): Scale the bucket index in v1. */
    register int p __asm__("$3") = priority;
    /* DEBT(REG): Form the bucket address in v0. */
    register OpBucket10 *head __asm__("$2");
    OpBucket10 *last;
    OpBucket10 *pkt = (OpBucket10 *)pkt_;

    if (p >= limit) {
        p = limit - 1;
    }
    head = (OpBucket10 *)table;
    p *= sizeof(OpBucket10);
    head = (OpBucket10 *)((u8 *)head + p);

    last = head->last;
    last->next = pkt;
    OP_BUCKET_APPEND(head, pkt);
}

#endif
