#include "anchor_emitter.h"

extern EgoClass g_ego_anc_bld_class; /* EgoAncBld */

void EgoAncBld_init_anchor(EgoAncBldAnchorInit *a)
{
    EgoAncBldAnchorInit *ap = a;
    EgoClass *klass = &g_ego_anc_bld_class;
    EgoAncBldAnchor *o = ap->object;
    u16 maxParticles = sizeof(o->particles) / sizeof(o->particles[0]);
    EgoNode *p = ap->parent;
    u16 particleSize = sizeof(o->particles[0]);

    ap->storage = o->particles;
    ap->capacity = maxParticles;
    ap->stride = particleSize;

    EgoAttachNode(&o->ring.node, p, klass);

    {
        EgoRing *ring = &ap->object->ring;
        ring->capacity = ap->capacity;
        ring->storage = (u8 *)ap->storage;
        ring->stride = ap->stride;
        ring->readIndex = 0;
        ring->usedCount = 0;
        ring->writeIndex = 0;
        o->origin = ap->origin;
        o->transform = ap->transform;
        o->age = 0.0f;
    }
}
