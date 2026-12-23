#include "p6_overlay.h"

typedef struct {
    EgoNode node;
    void *p1C;
    void *p20;
    void *p24;
    int flags;
} Obj4DB0_09247_4db0;

typedef struct {
    Obj4DB0_09247_4db0 *obj;
} Arg4DB0;

void EgoChrDraw_enable(Arg4DB0 *a)
{
    a->obj->flags |= 1;
}
