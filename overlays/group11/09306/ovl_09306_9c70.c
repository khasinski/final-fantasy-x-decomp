#include "ego_ofs_ivec.h"

extern void EgoIVec_init_base(EgoOfsIVecInit *);
extern void ego_stub_return_arg(EgoIVec *);

void EgoOfsIVec_init_base(register EgoOfsIVecInit *a)
{
    EgoIVec_init_base(a);
    ego_stub_return_arg(a->source);
    a->obj->source = a->source;
}
