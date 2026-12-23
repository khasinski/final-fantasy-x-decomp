#include "particle_runtime.h"
#include "externs.h"

extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00CC0[];
extern int D_01B013E0;
extern u8 D_01B04CA0[];


int macalania_spring3_s2_ripple_init(Slot80 *p)
{
    int idx = p - D_01B00CC0;

    func_01B03970(D_01B04CA0, D_01B012C0);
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
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07624399662017822f;
    /* DEBT(ORDER): Keep p live across this instruction boundary. */
    __asm__("" : "+r"(p));
    p->pose.scale[3] = 1.0f;

    if (idx == 0 && D_01B013E0 >= 0x3B1) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0609951987862587f;
    }
    return 1;
}
