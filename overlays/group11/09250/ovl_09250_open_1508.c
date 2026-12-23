#include "particle_runtime.h"

extern HeapCfg *D_01B0055C;
extern HeapMgr D_01B00560;
extern int D_01B00850;
extern char D_01B02B00[];

extern int func_01B01E48(char *, ...);

int shield_break_shield_init(Slot80 *p)
{
    func_01B01E48(D_01B02B00, D_01B00850);
    g_PppCurrentHeapMgr = &D_01B00560;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0055C->parts, 1), 1);
    p->pose.position.x = -33.0f;
    p->pose.position.y = -18.0f;
    p->pose.position.z = 21.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.155596003f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
