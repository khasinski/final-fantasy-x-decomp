#include "children.h"
#include "short_visit.h"
#include "attach.h"
#include "shared/particle/trail/trail_ring.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

void EgoRing_visit_children(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void EgoRing_append_child(EgoAppendChildArg *msg)
{
    EgoAppendChild(msg);
}

void EgoRing_detach(EgoNode **node)
{
    EgoDetachChild(*node);
}

/* This variant puts storage before capacity and has no segments. */
typedef struct {
    TrailRing *obj;
    EgoNode *parent;
    void *storage;
    u16 capacity, stride;
} TrailRingInit;

void EgoRing_init(TrailRingInit *msg)
{
    EgoAttachNode(&msg->obj->node, msg->parent, &g_ego_ring_class);
    msg->obj->max = msg->capacity;
    msg->obj->buf = msg->storage;
    msg->obj->stride = msg->stride;
    msg->obj->tail = 0;
    msg->obj->count = 0;
    msg->obj->head = 0;
}

void EgoRing_free(void) {
}
