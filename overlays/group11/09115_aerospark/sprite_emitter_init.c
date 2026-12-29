#include "sprite_emitter.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_anc_bld_class; /* EgoAncBld */

void EgoAncBld_init(EgoAncBldInit *a0)
{
    EgoClass *klass = &g_ego_anc_bld_class;
    EgoAncBld *n = a0->node;
    EgoNode *p = a0->parent;

    a0->capacity = sizeof(n->particles) / sizeof(n->particles[0]);
    a0->storage = n->particles;
    a0->stride = sizeof(n->particles[0]);

    EgoAttachNode(&n->ring.node, p, klass);

    {
        EgoAncBld *m = a0->node;
        void *spawnPos = a0->spawnPos;
        m->ring.capacity = a0->capacity;
        m->ring.storage = (u8 *)a0->storage;
        m->ring.stride = a0->stride;
        m->ring.readIndex = 0;
        m->ring.usedCount = 0;
        m->ring.writeIndex = 0;
        sceVu0CopyVector(n->spawnPos, spawnPos);
    }

    n->age = 0;
    n->cooldown = 0;
}
