#include "sprite_emitter.h"

typedef struct Arg7048 {
    SpriteEmitter *node;
    SpriteTreeNode *parent;
    void *f8;
    u16 fC;
    u16 fE;
    void *f10;
} Arg7048;

extern u8 D_01B04FA8[];
extern void func_002DD0B0(void *, void *);

void func_01B07048(Arg7048 *a0)
{
    /* DEBT(REG): Retain the vtable address in v1 across the ring setup. */
    register void *vt __asm__("$3") = D_01B04FA8;
    SpriteEmitter *n = a0->node;
    SpriteTreeNode *p = a0->parent;

    a0->fC = 0x80;
    a0->f8 = n->particles;
    a0->fE = 0x40;

    n->ring.node.vtable = vt;
    n->ring.node.mark = 0xFF;
    n->ring.node.last = &n->ring.node;
    n->ring.node.first = &n->ring.node;
    n->ring.node.parent = p;
    n->ring.node.flags = 0;
    if (p != 0) {
        n->ring.node.next = p;
        n->ring.node.prev = p->last;
        if (p->last == p) {
            p->first = &n->ring.node;
        } else {
            p->last->next = &n->ring.node;
        }
        p->last = &n->ring.node;
        p->childCount += 1;
    }

    {
        SpriteEmitter *m = a0->node;
        void *f10 = a0->f10;
        m->ring.capacity = a0->fC;
        m->ring.storage = a0->f8;
        m->ring.stride = a0->fE;
        m->ring.readIndex = 0;
        m->ring.usedCount = 0;
        m->ring.writeIndex = 0;
        func_002DD0B0(n->v40, f10);
    }

    n->age = 0;
    n->cooldown = 0;
}
