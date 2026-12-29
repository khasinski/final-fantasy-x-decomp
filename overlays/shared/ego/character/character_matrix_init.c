#include "shared/ego/effect_scheduler.h"

extern void EgoMat_init_base(EgoStdMatInit *);
extern void ego_stub_return_arg(void *);

void EgoChrMat_init_base(register EgoStdMatInit *s0)
{
    EgoStdMat *n = s0->obj;

    EgoMat_init_base(s0);
    ego_stub_return_arg(s0->n0);
    ego_stub_return_arg(s0->n1);
    ego_stub_return_arg(s0->n2);
    n->n0 = s0->n0;
    n->n1 = s0->n1;
    n->n2 = s0->n2;
    n->parent = s0->parent;
    n->order = 0;
}
