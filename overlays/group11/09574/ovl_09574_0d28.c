#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *D_01B007D8;
extern HeapMgr D_01B007E0;
extern void *D_01B00920;
extern s32 D_01B00928;

struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

static __inline__ void start_part(HeapMgr *env, Slot80 *p, HeapMgr **envslot)
{
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B007D8->parts);
    *envslot = env;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
}

int blaster_beam_part_start(Slot80 *p)
{
    float s;
    s32 flag;
    start_part(&D_01B007E0, p, &g_PppCurrentHeapMgr);
    Ch_OptposGet(D_01B00920, 0x10, &p->pose.position.x);

    s = D_01B0079C;
    flag = D_01B00928;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;

    if (flag != 0) {
        op_oef2_se_3d_on(D_01B007D4, &p->pose.position.x, 0x100);
    }
    return 1;
}
