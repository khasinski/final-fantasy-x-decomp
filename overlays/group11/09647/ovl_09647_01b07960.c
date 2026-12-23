#include "p6_overlay.h"
#include "p6_attach.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

typedef struct {
    EgoNode node;
    void *p1C;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
} Obj7960;

typedef struct {
    Obj7960 *obj;
    EgoNode *parent;
    void *p08;
    u16 h0C;
    u16 h0E;
} Arg7960;

void EgoRing_init(Arg7960 *a)
{
    u16 h0E;
    EgoAttachNode(&a->obj->node, a->parent, &g_ego_ring_class);
    a->obj->h20 = a->h0C;
    a->obj->p1C = a->p08;
    h0E = a->h0E;
    a->obj->h24 = 0;
    a->obj->h28 = 0;
    a->obj->h26 = 0;
    a->obj->h22 = h0E;
}
