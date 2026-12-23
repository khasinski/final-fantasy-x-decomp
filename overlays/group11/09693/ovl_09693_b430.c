#include "p6_pair.h"
#include "externs.h"

extern void power_wave_parented_caster_task(EgoPairTask9693 *);

int power_wave_parented_caster_start(EgoPair9693 *w, EgoPairActor *actor, int side, EgoVec *origin, EgoStdMat *parent)
{
    void *m[3];
    m[0] = w;
    m[1] = (void *)power_wave_parented_caster_task;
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
