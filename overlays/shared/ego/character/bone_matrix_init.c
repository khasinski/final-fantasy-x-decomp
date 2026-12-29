#include "shared/ego/task_and_control_init.h"
#include "shared/ego/transform_node_init.h"

extern void EgoMat_init_base(void *);
extern void ego_stub_return_arg(void *);
void EgoBoneMat_init_base(register TransformNodeInit *msg) {
    EgoBoneMat *bone = msg->object;
    EgoMat_init_base(msg);
    ego_stub_return_arg(msg->position);
    ego_stub_return_arg(msg->rotation);
    ego_stub_return_arg(msg->scale);
    bone->base.positionNode = msg->position;
    bone->base.rotationNode = msg->rotation;
    bone->base.scaleNode = msg->scale;
    bone->base.parent = 0;
    bone->base.order = 0;
}
