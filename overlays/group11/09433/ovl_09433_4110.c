#include "ego_anc_bld.h"

extern EgoClass g_ego_anc_bld_class; /* EgoAncBld */

void EgoAncBld_init_source(EgoAncBldInit *arg)
{
    EgoAncBld *billboards = arg->object;
    EgoNode *parent = arg->parent;

    billboards->ring.node.klass = &g_ego_anc_bld_class;
    arg->capacity = 128;
    arg->storage = billboards->particles;
    arg->stride = sizeof(SpriteParticle);

    EgoLinkChild(&billboards->ring.node, parent);
    arg->object->ring.capacity = arg->capacity;
    arg->object->ring.storage = (u8 *)arg->storage;
    arg->object->ring.stride = arg->stride;
    arg->object->ring.readIndex = 0;
    arg->object->ring.usedCount = 0;
    arg->object->ring.writeIndex = 0;

    billboards->source = arg->source;
    billboards->cooldown = 0;
    billboards->finished = 0;
}
