#include "shared/ego/effect_scheduler.h"

extern void EgoMat_init_base(EgoStdMatInit *);
extern void ego_stub_return_arg(void *);

void EgoChrMat_init_base(register EgoStdMatInit *msg)
{
    EgoStdMat *matrix = msg->obj;

    EgoMat_init_base(msg);
    ego_stub_return_arg(msg->positionNode);
    ego_stub_return_arg(msg->rotationNode);
    ego_stub_return_arg(msg->scaleNode);
    matrix->positionNode = msg->positionNode;
    matrix->rotationNode = msg->rotationNode;
    matrix->scaleNode = msg->scaleNode;
    matrix->parent = msg->parent;
    matrix->order = 0;
}
