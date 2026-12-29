#include "shared/ego/effect_scheduler.h"
#include "attach.h"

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

void EgoRing_init(EgoRingViewInit *msg)
{
    EgoAttachNode(&msg->obj->node, msg->parent, &g_ego_ring_class);
    msg->obj->capacity = msg->capacity;
    msg->obj->storage = msg->storage;
    msg->obj->stride = msg->stride;
    msg->obj->readIndex = 0;
    msg->obj->usedCount = 0;
    msg->obj->writeIndex = 0;
}
