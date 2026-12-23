#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00840[];
extern int D_01B012D0;
extern u8 D_01B04B80[];


int macalania_spring3_s1_ripple_init(Slot80 *p)
{
    int idx;

    func_01B03970(D_01B04B80, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 13), 1);

    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07f;
    idx = p - D_01B00840;
    /* DEBT(ORDER): Keep p, idx live across this instruction boundary. */
    __asm__("" : "+r"(p) : "r"(idx));
    p->pose.scale[3] = 1.0f;

    if (idx == 0 && D_01B012D0 >= 0x415) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.056f;
    }
    return 1;
}
