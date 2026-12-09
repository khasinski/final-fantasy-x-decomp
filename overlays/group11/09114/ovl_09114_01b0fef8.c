#include "directional_sprite_emitter.h"

extern P6NodeVt g_vt_fef8;
extern void func_002DD0B0(void *, void *);

void func_01B0FEF8(DirectionalSpriteEmitterInit *a)
{
    /* DEBT(REG): Keep the vtable address in v1 during the node attachment. */
    register P6NodeVt *vt __asm__("$3") = &g_vt_fef8;
    DirectionalSpriteEmitter *o = a->object;
    P6Node *p = a->parent;

    a->capacity = 0x100;
    a->storage = o->particles;
    a->stride = 0x40;
    o->ring.node.vt = vt;
    o->ring.node.mark = 0xFF;
    o->ring.node.last = &o->ring.node;
    o->ring.node.first = &o->ring.node;
    o->ring.node.parent = p;
    o->ring.node.b1B = 0;
    if (p != 0) {
        o->ring.node.next = p;
        o->ring.node.prev = p->last;
        if (p->last == p) {
            p->first = &o->ring.node;
        } else {
            p->last->next = &o->ring.node;
        }
        p->last = &o->ring.node;
        p->count++;
    }
    {
        DirectionalSpriteEmitter *o2 = a->object;
        u16 h0C = a->capacity;
        /* DEBT(REG): Keep the particle storage pointer in a2 across the ring field stores. */
        register void *p08 __asm__("$6") = a->storage;
        void *p14;
        u16 h0E;
        o2->ring.capacity = h0C;
        p14 = a->velocity;
        h0E = a->stride;
        o2->ring.storage = p08;
        o2->ring.stride = h0E;
        o2->ring.readIndex = 0;
        o2->ring.usedCount = 0;
        o2->ring.writeIndex = 0;
        func_002DD0B0(o->velocity, p14);
    }
    func_002DD0B0(o->origin, a->origin);
    o->age = 0;
    o->field70 = 0;
}
