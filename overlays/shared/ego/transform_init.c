#include "effect_scheduler.h"
#include "transform_node_init.h"

/* F2 TU rank 167: transform component node constructor. Compiled with -O0. */

extern EgoClass g_ego_vec_class; /* EgoVec in 09047. Other placements select other classes. */

void ego_obj_init_base(TransformNodeInit *a);

void ego_obj_init_class_last(TransformNodeInit *msg)
{
    ego_obj_init_base(msg);
    ((EgoNode *)msg->object)->klass = &g_ego_vec_class;
}
