#include "p6_overlay.h"
#include "../../transform_node_init.h"

/* F2 TU rank 167: transform component node constructor. Compiled with -O0. */

extern EgoClass D_01B02670; /* EgoVec in 09047. Other placements select other classes. */

void func_01B07790(TransformNodeInit *a);

void func_01B07610(TransformNodeInit *a)
{
    func_01B07790(a);
    ((EgoNode *)a->object)->klass = &D_01B02670;
}
