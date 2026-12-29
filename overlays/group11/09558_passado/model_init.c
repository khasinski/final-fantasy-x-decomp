#include "character_overlay.h"

extern EgoClass g_ego_omd_class; /* EgoOmd */

void EgoOmd_init(void *message)
{
    MeshInit *arg = message;
    MeshDraw *draw = arg->draw;
    EgoLinkChild(&draw->node, arg->parent);
    draw->transform = arg->transform;
    draw->mesh = arg->mesh;
    draw->color = 0x80808080;
    arg->draw->node.klass = &g_ego_omd_class;
}
