#include "model_node.h"

extern EgoClass D_01B03650; /* EgoOmd */

void EgoOmd_init(void *message)
{
    MeshInit *arg = message;
    MeshDraw *draw = arg->draw;
    EgoLinkChild(&draw->node, arg->parent);
    draw->transform = arg->transform;
    draw->mesh = arg->mesh;
    draw->color = 0x80808080;
    arg->draw->node.klass = &D_01B03650;
}
