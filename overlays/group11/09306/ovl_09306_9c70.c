#include "common.h"

typedef struct {
    u8 pad00[0x3C];
    void *p3C;
} Obj9C70;

typedef struct {
    Obj9C70 *obj;
    void *p04;
    void *p08;
} Arg9C70;

extern void EgoIVec_init_base(Arg9C70 *);
extern void ego_stub_return_arg(void *);

void EgoOfsIVec_init_base(register Arg9C70 *a)
{
    EgoIVec_init_base(a);
    ego_stub_return_arg(a->p08);
    a->obj->p3C = a->p08;
}
