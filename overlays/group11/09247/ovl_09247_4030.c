#include "p6_overlay.h"

typedef struct {
    EgoNode node;
    u8 pad1C[0xDC];
    int flags;
    int wFC;
} Obj4030_09247_4030;

typedef struct {
    Obj4030_09247_4030 *obj;
    int val;
} Arg4030;

void EgoNdPartL_set_param(Arg4030 *a)
{
    a->obj->wFC = a->val;
}

void EgoNdPartL_set_visible(Arg4030 *a)
{
    Obj4030_09247_4030 *o = a->obj;
    if (a->val != 0) {
        o->flags &= 0xFFFFFFFD;
    } else {
        o->flags |= 2;
    }
}
