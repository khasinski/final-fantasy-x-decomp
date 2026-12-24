#include "p6_overlay.h"
#include "p6_attach.h"

extern EgoClass g_ego_tbl_class; /* EgoTbl */

typedef struct {
    EgoNode node;
    void *p1C;
    u16 h20;
    u16 h22;
} Obj77A8;

typedef struct {
    Obj77A8 *obj;
    EgoNode *parent;
    void *p08;
    u16 h0C;
    u16 h0E;
} Arg77A8;

void EgoTbl_init(Arg77A8 *a)
{
    EgoAttachNode(&a->obj->node, a->parent, &g_ego_tbl_class);
    a->obj->h20 = a->h0C;
    a->obj->p1C = a->p08;
    a->obj->h22 = a->h0E;
}
