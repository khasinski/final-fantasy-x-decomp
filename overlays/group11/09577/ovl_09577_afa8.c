#include "p6_overlay.h"
#include "p6_attach.h"

extern EgoClass D_01B05AE0; /* EgoDttTail */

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
    EgoAttachNode(&a->obj->node, a->parent, &D_01B05AE0);
    a->obj->p1C = a->p08;
}
