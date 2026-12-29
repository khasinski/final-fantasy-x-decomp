#include "ego_mul_vec.h"

extern void EgoNode_attach(EgoMulVecInit *init);

void EgoMulVec_init(EgoMulVecInit *init)
{
    init->vec->base.node.klass = &g_ego_mul_vec_class;
    EgoNode_attach(init);
    init->vec->source = init->source;
    init->vec->factor.x = 1.0f;
    init->vec->factor.y = 1.0f;
    init->vec->factor.z = 1.0f;
    init->vec->factor.w = 1.0f;
}
