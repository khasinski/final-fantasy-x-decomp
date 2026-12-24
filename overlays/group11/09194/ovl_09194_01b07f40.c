#include "ego_children.h"
#include "p6_short_visit.h"
#include "p6_attach.h"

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

/* The ring in 09194 puts storage before capacity and has no segments. */
typedef struct {
    EgoNode node;
    void *storage;
    u16 capacity, stride;
    u16 writeIndex, usedCount, readIndex;
} EgoRingView;

typedef struct {
    EgoRingView *obj;
    EgoNode *parent;
    void *storage;
    u16 capacity, stride;
} EgoRingViewInit;

void EgoRing_init(EgoRingViewInit *arg)
{
    EgoAttachNode(&arg->obj->node, arg->parent, &g_ego_ring_class);
    arg->obj->capacity = arg->capacity;
    arg->obj->storage = arg->storage;
    arg->obj->stride = arg->stride;
    arg->obj->readIndex = 0;
    arg->obj->usedCount = 0;
    arg->obj->writeIndex = 0;
}

void EgoRing_free(void) {
}
