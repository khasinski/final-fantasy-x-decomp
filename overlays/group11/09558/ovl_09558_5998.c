#include "model_node.h"

extern P6NodeVt D_01B03650;

void func_01B05998(MeshInit *arg)
{
    MeshDraw *draw = arg->draw;
    P6LinkChild(&draw->node, arg->parent);
    draw->transform = arg->transform;
    draw->mesh = arg->mesh;
    draw->color = 0x80808080;
    arg->draw->node.vt = &D_01B03650;
}
