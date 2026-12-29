#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_grp_pos_class;

void EgoGrpPos_init(EgoGrpPosInit *a)
{
    EgoLinkChild(&a->obj->position.node, a->parent);
    a->obj->group = a->group;
    a->obj->position.node.klass = &g_ego_grp_pos_class;
}
