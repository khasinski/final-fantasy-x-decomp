#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

/* The ring in 09194, 09431 and 09647 puts storage before capacity and has no segments. */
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
