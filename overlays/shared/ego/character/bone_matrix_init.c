#include "shared/ego/task_and_control_init.h"
#include "shared/ego/transform_node_init.h"

extern void EgoMat_init_base(void *);
extern void ego_stub_return_arg(void *);
void EgoBoneMat_init_base(register TransformNodeInit *a0) {
    EgoBoneMat *bone = a0->object;
    EgoMat_init_base(a0);
    ego_stub_return_arg(a0->position);
    ego_stub_return_arg(a0->rotation);
    ego_stub_return_arg(a0->scale);
    bone->base.positionNode = a0->position;
    bone->base.rotationNode = a0->rotation;
    bone->base.scaleNode = a0->scale;
    bone->base.parent = 0;
    bone->base.order = 0;
}
