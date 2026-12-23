#include "particle_runtime.h"
#include "externs.h"

extern float D_01B00798;
extern HeapCfg *D_01B007D8;
extern HeapMgr D_01B007E0;

struct Chr;
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, const float *a, int b);

int effect_ppp_start_part_with_3d_se(Slot80 *p)
{
    float mtx[16];

    Ch_GetRootGlobalMatrix(D_01B00918, mtx);
    {
        HeapMgr **p3924 = &g_PppCurrentHeapMgr;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B007D8->parts);
        HeapMgr *env = &D_01B007E0;
        *p3924 = env;
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    }

    p->pose.position.x = 0.0f;
    {
        float s = D_01B00798;
        /* DEBT(REG): Keep one in $f0 to avoid an extra move. */
        register float one __asm__("$f0") = 1.0f;
        p->pose.position.w = one;
        p->pose.angles[3] = 1;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.scale[0] = s;
        p->pose.scale[1] = s;
        p->pose.scale[2] = s;
        p->pose.scale[3] = one;
    }

    op_oef2_se_3d_on(D_01B007D0, &mtx[12], 0x100);
    return 1;
}
