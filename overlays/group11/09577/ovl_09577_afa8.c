#include "p6_overlay.h"
#include "p6_attach.h"

extern EgoClass g_ego_dtt_tail_class; /* EgoDttTail */

typedef struct {
    EgoNode node;
    void *p1C;
} ObjAFA8;

typedef struct {
    ObjAFA8 *obj;
    EgoNode *parent;
    void *p08;
} ArgAFA8;

void EgoDttTail_init(ArgAFA8 *a)
{
    EgoAttachNode(&a->obj->node, a->parent, &g_ego_dtt_tail_class);
    a->obj->p1C = a->p08;
}
