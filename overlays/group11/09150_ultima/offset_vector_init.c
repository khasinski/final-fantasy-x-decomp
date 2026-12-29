#include "shared/ego/math/ofs_vec.h"

extern void EgoNode_attach(EgoOfsVecInit *);

void EgoOfsVec_init_base(register EgoOfsVecInit *a)
{
    EgoNode_attach(a);
    a->obj->source = a->source;
    a->obj->position.v.w = 1.0f;
}
