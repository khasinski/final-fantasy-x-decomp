#include "directional_sprite_emitter.h"

extern P6NodeVt g_vt_fef8;
extern void func_002DD0B0(void *, void *);

void func_01B0FEF8(DirectionalSpriteEmitterInit *init)
{
    P6NodeVt *vt = &g_vt_fef8;
    DirectionalSpriteEmitter *emitter = init->object;
    P6Node *parent = init->parent;

    init->capacity = sizeof(emitter->particles) / sizeof(emitter->particles[0]);
    init->storage = emitter->particles;
    init->stride = sizeof(emitter->particles[0]);
    emitter->ring.node.vt = vt;
    emitter->ring.node.mark = 0xFF;
    emitter->ring.node.last = &emitter->ring.node;
    emitter->ring.node.first = &emitter->ring.node;
    emitter->ring.node.parent = parent;
    emitter->ring.node.b1B = 0;
    if (parent != 0) {
        emitter->ring.node.next = parent;
        emitter->ring.node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &emitter->ring.node;
        } else {
            parent->last->next = &emitter->ring.node;
        }
        parent->last = &emitter->ring.node;
        parent->count++;
    }
    {
        DirectionalSpriteEmitter *ringOwner = init->object;
        u16 capacity = init->capacity;
        SpriteParticle *storage = init->storage;
        void *velocity;
        u16 stride;
        ringOwner->ring.capacity = capacity;
        velocity = init->velocity;
        stride = init->stride;
        ringOwner->ring.storage = storage;
        ringOwner->ring.stride = stride;
        ringOwner->ring.readIndex = 0;
        ringOwner->ring.usedCount = 0;
        ringOwner->ring.writeIndex = 0;
        func_002DD0B0(emitter->velocity, velocity);
    }
    func_002DD0B0(emitter->origin, init->origin);
    emitter->age = 0.0f;
    emitter->field70 = 0;
}
