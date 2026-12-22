#include "ego_children.h"
#include "p6_short_visit.h"
#include "p6_attach.h"

extern EgoClass g_vtbl_7f40; /* EgoRing */

void ovl_09194_01b07f40(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void ovl_09194_01b07fd0(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void ovl_09194_01b08008(EgoNode **node)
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

void ovl_09194_01b08070(EgoRingViewInit *arg)
{
    EgoAttachNode(&arg->obj->node, arg->parent, &g_vtbl_7f40);
    arg->obj->capacity = arg->capacity;
    arg->obj->storage = arg->storage;
    arg->obj->stride = arg->stride;
    arg->obj->readIndex = 0;
    arg->obj->usedCount = 0;
    arg->obj->writeIndex = 0;
}

void ovl_09194_01b08100(void) {
}
