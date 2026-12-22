#include "p6_pair.h"

extern u8 D_01B00960[];

void func_01B0AE48(EgoPairTask9622 *);
void func_01B0B278(EgoDecayTask *);
void func_01B0DA98(void *);
void EgoNode_detach(void *);
void func_01B11D80(void *);
void func_01B11E78(void *);
void func_01B135A0(void *);
void func_01B13648(void *);
void func_01B16578(void *);
void EgoNdPart_free(void *);
void EgoTask_init(void *);
void EgoListItm_unlink(void *);
void EgoTaskTag_push_back(void *);

void func_01B0B1F0(EgoPair9622 *w, EgoPairActor *chr, int idx, EgoVec *origin)
{
    void *m[3];

    m[0] = w;
    m[1] = (void *)func_01B0AE48;
    m[2] = w;
    EgoTask_init(m);

    m[0] = D_01B00960;
    m[1] = w;
    EgoTaskTag_push_back(m);

    w->common.secondOrigin = origin;
    w->common.side = idx;
    w->common.actor = chr;
    w->common.state = 0;
}

#define SHARED_FN func_01B0B278
#include "shared/func_01B0B278_09622.inc.c"
#undef SHARED_FN
