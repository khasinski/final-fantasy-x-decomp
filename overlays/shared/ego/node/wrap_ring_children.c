#include "children.h"
#include "short_visit.h"
#include "attach.h"
#include "shared/particle/trail/trail_ring.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

void EgoRing_visit_children(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void EgoRing_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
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

void EgoRing_init(TrailRingInit *arg)
{
    EgoAttachNode(&arg->obj->node, arg->parent, &g_ego_ring_class);
    arg->obj->max = arg->capacity;
    arg->obj->buf = arg->storage;
    arg->obj->stride = arg->stride;
    arg->obj->tail = 0;
    arg->obj->count = 0;
    arg->obj->head = 0;
}

void EgoRing_free(void) {
}
