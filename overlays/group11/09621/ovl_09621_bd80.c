#include "common.h"

#include "../../types/Obj0CE8.h"

#include "../../types/Arg0CE8.h"

void EgoCam_set_eye_src(Arg0CE8 *a)
{
    void *v = a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u128 = v;
    } else {
        a->obj.u128 = 0;
    }
}

void EgoCam_set_target_src(Arg0CE8 *a)
{
    void *v = a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u12C = v;
    } else {
        a->obj.u12C = 0;
    }
}
