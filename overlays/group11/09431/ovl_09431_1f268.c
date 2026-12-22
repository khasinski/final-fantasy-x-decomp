#include "p6_overlay.h"

typedef struct {
    EgoNode node;
    void *buffer;
    u16 capacity, stride, index, count, cursor;
    u8 pad2A[0x3C - 0x2A];
    float f3C;
    u8 pad40[0x50 - 0x40];
    float v50[3];
    u8 pad5C[0x70 - 0x5C];
    void *source;
    float f74;
    u32 w78;
    u16 h7C, h7E, h80, h82;
} RingNode_09431;

typedef struct {
    RingNode_09431 *obj;
    EgoNode *parent;
    void *buffer;
    u16 capacity, stride;
    void *source;
} RingInit;

extern EgoClass D_01B199E0; /* EgoLzrMv */

static inline void link_node(EgoNode *n, EgoNode *parent)
{
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = parent;
    n->b1B = 0;
    if (parent) {
        n->next = parent;
        n->prev = parent->last;
        if (parent->last == parent) {
            parent->first = n;
        } else {
            parent->last->next = n;
        }
        parent->last = n;
        parent->count++;
    }
}

void ovl_09431_1f268(RingInit *message)
{
    register RingInit *msg __asm__("$9") = message; /* DEBT(REG): pin to match ee-gcc register allocation */
    RingNode_09431 *n = msg->obj;

    link_node(&n->node, msg->parent);
    {
        RingNode_09431 *ring = msg->obj;

        float unit = 1.0f;
        void *source = msg->source;
        ring->capacity = msg->capacity;
        ring->stride = msg->stride;
        ring->cursor = 0;
        ring->count = 0;
        ring->buffer = msg->buffer;
        ring->index = 0;
        ring->node.klass = &D_01B199E0;
        n->f3C = unit;
        n->v50[0] = 0.0f;
        n->v50[1] = 0.0f;
        n->v50[2] = 0.0f;
        n->source = source;
        n->cursor = 0;
        n->count = 0;
        n->h7C = 0;
        n->f74 = unit;
        n->h80 = 1;
        n->h7E = 0;
        n->h82 = 1;
        n->w78 = 0;
    }
}