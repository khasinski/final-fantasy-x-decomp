#include "ffx/oef2.h"
#include "se.h"

/* F2 TU rank 75: EgoSe start / constructor. Compiled with -O0. */

void EgoNode_attach(EgoSeInit *a);

void EgoSe_start(register EgoSeStart *msg)
{
    msg->obj->delay = msg->delay;
    msg->obj->flags |= 1;
}

void EgoSe_init_base(register EgoSeInit *msg)
{
    EgoSe *obj = msg->obj;

    EgoNode_attach(msg);
    obj->se = op_oef2_a_get(msg->res, OEF2_TABLE_SOUNDS, msg->index);
    obj->frame = msg->frame;
    obj->pos = msg->pos;
    obj->pan = 64;
    obj->volumeScale = 256;
    obj->flags = 0;
}
