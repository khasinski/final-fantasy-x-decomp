#include "shared/ego/effect_scheduler.h"

extern void EgoMat_init_base(EgoStdMatInit *);
extern void ego_stub_return_arg(void *);

void EgoChrMat_init_base(register EgoStdMatInit *s0)
{
    EgoStdMat *n = s0->obj;

    EgoMat_init_base(s0);
    ego_stub_return_arg(s0->positionNode);
    ego_stub_return_arg(s0->rotationNode);
    ego_stub_return_arg(s0->scaleNode);
    n->positionNode = s0->positionNode;
    n->rotationNode = s0->rotationNode;
    n->scaleNode = s0->scaleNode;
    n->parent = s0->parent;
    n->order = 0;
}
