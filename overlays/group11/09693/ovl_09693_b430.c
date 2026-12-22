#include "p6_pair.h"
#include "externs.h"

extern void func_01B0B0C8(EgoPairTask9693 *);

int func_01B0B430(EgoPair9693 *w, EgoPairActor *actor, int side, EgoVec *origin, EgoStdMat *parent)
{
    void *m[3];
    m[0] = w;
    m[1] = (void *)func_01B0B0C8;
    m[2] = w;
    EgoTask_init(m);
    m[0] = D_01B00960;
    m[1] = w;
    EgoTaskTag_push_back(m);
    w->parent = parent;
    w->common.secondOrigin = origin;
    w->common.side = side;
    w->common.actor = actor;
    w->common.state = 0;
}
