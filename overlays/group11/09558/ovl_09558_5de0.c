#include "model_node.h"

typedef struct {
    CharacterDraw *obj;
    int count;
    u16 val;
} Arg5DE0;

void EgoChrOvr_start_ramp(Arg5DE0 *a0)
{
    CharacterDraw *o = a0->obj;
    float cnt = (float)a0->count;
    float one = 1.0f;
    u32 flags;
    u16 val;
    s16 msgVal;

    flags = o->flags;
    o->progress = one;
    flags |= 8;
    msgVal = a0->val;
    one = one / cnt;
    val = msgVal;
    o->flags = flags;
    o->hA8 = val;
    o->step = one;
}
