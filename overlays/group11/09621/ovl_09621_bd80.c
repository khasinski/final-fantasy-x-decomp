#include "common.h"

#include "../../types/Obj0CE8.h"

#include "../../types/Arg0CE8.h"

void func_01B10CE8(Arg0CE8 *a)
{
    void *v = a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u128 = v;
    } else {
        a->obj.u128 = 0;
    }
}

void func_01B10D08(Arg0CE8 *a)
{
    void *v = a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u12C = v;
    } else {
        a->obj.u12C = 0;
    }
}
