#include "p6_pair.h"

extern u8 D_01B00960[];

void func_01B0AE48(EgoPairTask9622 *);
void func_01B0B278(EgoDecayTask *);
void func_01B0DA98(void *);
void func_01B0DBC0(void *);
void func_01B11D80(void *);
void func_01B11E78(void *);
void func_01B135A0(void *);
void func_01B13648(void *);
void func_01B16578(void *);
void func_01B16680(void *);
void func_01B174D8(void *);
void func_01B17580(void *);
void func_01B178E0(void *);

void func_01B0B1F0(EgoPair9622 *w, EgoPairActor *chr, int idx, EgoVec *origin)
{
    void *m[3];

    m[0] = w;
    m[1] = (void *)func_01B0AE48;
    m[2] = w;
    func_01B174D8(m);

    m[0] = D_01B00960;
    m[1] = w;
    func_01B178E0(m);

    w->common.secondOrigin = origin;
    w->common.side = idx;
    w->common.actor = chr;
    w->common.state = 0;
}

#define SHARED_FN func_01B0B278
#include "shared/func_01B0B278_09622.inc.c"
#undef SHARED_FN
