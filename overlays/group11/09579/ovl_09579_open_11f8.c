#include "rcef_overlay.h"
#include "externs.h"


extern float D_01B01AA4;

extern void aqua_breath_ring_particle_spawn(RcefObj *, float, int, int);
extern void func_01B014D8(W3Task *);
extern void rcef_spark_child_spawn_task(W3Task *);

void rcef_dual_ring_emitter_task(W3Task *t)
{
    int i;
    int n = 20;
    float a;
    float ang;

    a = (float)(n - D_01B01AB4) / (float)n;
    D_01B01AC0 = a;
    if (a < 0.0f) {
        D_01B01AC0 = 0.0f;
    }
    ang = D_01B01AA4;
    for (i = 0; i < 2; i++) {
        RcefObj *o = rcefMainCreateTask(&D_00313CB0, func_01B014D8);
        aqua_breath_ring_particle_spawn(o, ang, i, 2);
    }
    D_01B01AB4++;
    if (D_01B01AB8 + 20 < D_01B01AB4) {
        t->flags |= 4;
    }
}

void rcef_spark_trail_parent_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float alpha;
    int cnt;

    alpha = D_01B01AC0 * 0.4f;
    cnt = t->frame[t->sp].count;
    if ((func_002EFD78() & 0xF) == 0) {
        W3Task *c = RcefStartTask(&D_00313CB0, rcef_spark_child_spawn_task);
        c->frame[c->sp].count = (sptr)t;
    }
    cnt++;
    if (cnt >= D_01B01AB8) {
        t->flags |= 4;
    } else {
        if (D_01B01AB8 - 5 < cnt) {
            alpha *= (float)(D_01B01AB8 - cnt) / 5.0f;
        }
        t->frame[t->sp].count = cnt;
    }
    o->rgba[3] = alpha;
}
