#include "p6_overlay.h"
#include "p6_attach.h"

extern EgoClass g_vt_dc20; /* EgoThLine */

typedef struct {
    EgoNode node;
    u8 pad1C[0x10];
    float f2C;
    void *p30;
    u32 w34;
    u32 w38;
} ObjDC20;

typedef struct {
    ObjDC20 *obj;
    EgoNode *parent;
    void *p08;
} ArgDC20;

void EgoThLine_init(ArgDC20 *a)
{
    EgoLinkChild(&a->obj->node, a->parent);
    a->obj->node.klass = &g_vt_dc20;
    a->obj->p30 = a->p08;
    a->obj->f2C = 1.0f;
    a->obj->w38 = 0;
}
