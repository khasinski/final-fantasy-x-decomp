#include "sprite_emitter.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_anc_bld_class; /* EgoAncBld */

void EgoAncBld_init(EgoAncBldInit *args)
{
    EgoClass *klass = &g_ego_anc_bld_class;
    EgoAncBld *emitter = args->node;
    EgoNode *parent = args->parent;

    args->capacity = sizeof(emitter->particles) / sizeof(emitter->particles[0]);
    args->storage = emitter->particles;
    args->stride = sizeof(emitter->particles[0]);

    EgoAttachNode(&emitter->ring.node, parent, klass);

    {
        EgoAncBld *m = args->node;
        void *spawnPos = args->spawnPos;
        m->ring.capacity = args->capacity;
        m->ring.storage = (u8 *)args->storage;
        m->ring.stride = args->stride;
        m->ring.readIndex = 0;
        m->ring.usedCount = 0;
        m->ring.writeIndex = 0;
        sceVu0CopyVector(emitter->spawnPos, spawnPos);
    }

    emitter->age = 0;
    emitter->cooldown = 0;
}
