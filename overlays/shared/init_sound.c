#include "ffx/oef2.h"
#include "shared/ego/se.h"

/* F2 TU rank 75: EgoSe start / constructor. Compiled with -O0. */

void EgoNode_attach(EgoSeInit *a);

void EgoSe_start(register EgoSeStart *a)
{
    a->obj->delay = a->delay;
    a->obj->flags |= 1;
}

void EgoSe_init_base(register EgoSeInit *a)
{
    EgoSe *obj = a->obj;

    EgoNode_attach(a);
    obj->se = op_oef2_a_get(a->res, OEF2_TABLE_SOUNDS, a->index);
    obj->frame = a->frame;
    obj->pos = a->pos;
    obj->vol = 64;
    obj->w28 = 256;
    obj->flags = 0;
}
