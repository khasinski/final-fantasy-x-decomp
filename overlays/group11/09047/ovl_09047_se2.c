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
    int res;                /* 0x10 */
    int idx;                /* 0x14 */
} EgoSeInit;

void func_01B0A550(EgoSeInit *a);

void func_01B0A260(register EgoSeStart *a)
{
    a->obj->delay = a->delay;
    a->obj->flags |= 1;
}

void func_01B0A2A8(register EgoSeInit *a)
{
    EgoSe *obj = a->obj;

    func_01B0A550(a);
    obj->se = op_oef2_a_get((struct Oef2Hdr *)a->res, 6, a->idx);
    obj->frame = a->frame;
    obj->pos = a->pos;
    obj->vol = 64;
    obj->w28 = 256;
    obj->flags = 0;
}
