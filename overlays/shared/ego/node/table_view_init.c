#include "shared/ego/effect_scheduler.h"
#include "attach.h"

extern EgoClass g_ego_tbl_class; /* EgoTbl */

/* The table in 09194, 09431 and 09647 puts storage before capacity. */
typedef struct {
    EgoNode node;
    void *storage;
    u16 capacity, stride;
} EgoTblView;

typedef struct {
    EgoTblView *obj;
    EgoNode *parent;
    void *storage;
    u16 capacity, stride;
} EgoTblViewInit;

void EgoTbl_init(EgoTblViewInit *msg)
{
    EgoAttachNode(&msg->obj->node, msg->parent, &g_ego_tbl_class);
    msg->obj->capacity = msg->capacity;
    msg->obj->storage = msg->storage;
    msg->obj->stride = msg->stride;
}
