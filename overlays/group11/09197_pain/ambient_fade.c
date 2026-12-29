#include "ambient_light.h"
#include "ffx/rc_vu0.h"

typedef struct {
    EgoBgAmb *obj;
    int flag;
    float val;
} EgoBgAmbFadeArg;

void EgoBgAmb_start_fade(EgoBgAmbFadeArg *args)
{
    EgoBgAmb *obj = args->obj;
    obj->step = args->val;
    if (args->flag != 0) {
        obj->smooth = 1;
    } else {
        obj->smooth = 0;
        {
            register float *dst = obj->delta;
            register float *src1 = obj->target;
            register float *src2 = obj->current;
            RC_VEC4_SUB(dst, src1, src2);
        }
        obj->progress = 0.0f;
    }
}
