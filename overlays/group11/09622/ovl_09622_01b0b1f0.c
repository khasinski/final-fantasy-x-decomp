#include "p6_pair.h"

extern u8 D_01B00960[];

void power_wave_caster_motion_task(EgoPairTask9622 *);
void power_wave_orb_decay_task(EgoDecayTask *);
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

void power_wave_caster_motion_start(EgoPair9622 *w, EgoPairActor *chr, int idx, EgoVec *origin)
{
    void *m[3];

    m[0] = w;
    m[1] = (void *)power_wave_caster_motion_task;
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

#define SHARED_FN power_wave_orb_decay_task
#include "shared/func_01B0B278_09622.inc.c"
#undef SHARED_FN
