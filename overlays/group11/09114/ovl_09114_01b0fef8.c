#include "directional_sprite_emitter.h"
#include "ovl_resident.h"

extern EgoClass g_vt_fef8; /* EgoAncBld */

void func_01B0FEF8(EgoAncBldDirectionalInit *init)
{
    EgoClass *klass = &g_vt_fef8;
    EgoAncBldDirectional *emitter = init->object;
    EgoNode *parent = init->parent;

    init->capacity = sizeof(emitter->particles) / sizeof(emitter->particles[0]);
    init->storage = emitter->particles;
    init->stride = sizeof(emitter->particles[0]);
    EgoAttachNode(&emitter->ring.node, parent, klass);
    {
        EgoAncBldDirectional *ringOwner = init->object;
        u16 capacity = init->capacity;
        SpriteParticle *storage = init->storage;
        void *velocity;
        u16 stride;
        ringOwner->ring.capacity = capacity;
        velocity = init->velocity;
        stride = init->stride;
        ringOwner->ring.storage = (u8 *)storage;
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
