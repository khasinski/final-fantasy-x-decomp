#include "ffx/oef2.h"
#include "p6_overlay.h"

/* F2 TU rank 75: EgoSe start / constructor. Compiled with -O0. */

typedef struct EgoSeStart {
    EgoSe *obj;
    int delay;
} EgoSeStart;

typedef struct EgoSeInit {
    EgoSe *obj;
    int w04;
    EgoStdMat *frame;        /* 0x08 */
    EgoVec *pos;          /* 0x0C */
    struct Oef2Hdr *res;    /* 0x10 */
    int idx;                /* 0x14 */
} EgoSeInit;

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
    obj->se = op_oef2_a_get(a->res, 6, a->idx);
    obj->frame = a->frame;
    obj->pos = a->pos;
    obj->vol = 64;
    obj->w28 = 256;
    obj->flags = 0;
}
