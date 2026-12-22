#include "p6_overlay.h"
#include "../../transform_node_init.h"

/* F2 TU rank 167: transform component node constructor. Compiled with -O0. */

extern EgoNodeClass D_01B02670; /* EgoVec */

void func_01B07790(TransformNodeInit *a);

void func_01B07610(TransformNodeInit *a)
{
    func_01B07790(a);
    ((P6Node *)a->object)->vt = &D_01B02670;
}
