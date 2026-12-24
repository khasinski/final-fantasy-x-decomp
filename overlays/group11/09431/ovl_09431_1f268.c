#include "total_annihilation.h"
#include "p6_attach.h"

extern EgoClass g_ego_lzr_mv_class; /* EgoLzrMv */

void EgoLzrMv_init(EgoLzrMvInit *msg)
{
    EgoLzrMv *emitter = msg->emitter;

    EgoLinkChild(&emitter->ring.node, msg->parent);
    msg->emitter->ring.capacity = msg->capacity;
    msg->emitter->ring.points = msg->points;
    msg->emitter->ring.stride = msg->stride;
    msg->emitter->ring.cursor = 0;
    msg->emitter->ring.count = 0;
    msg->emitter->ring.index = 0;
    msg->emitter->ring.node.klass = &g_ego_lzr_mv_class;
    emitter->position.w = 1.0f;
    emitter->rotation.x = 0;
    emitter->rotation.y = 0;
    emitter->rotation.z = 0;
    emitter->source = msg->source;
    emitter->ring.cursor = 0;
    emitter->ring.count = 0;
    emitter->h7C = 0;
    emitter->alpha = 1.0f;
    emitter->enabled = 1;
    emitter->active = 0;
    emitter->h82 = 1;
    emitter->w78 = 0;
}
