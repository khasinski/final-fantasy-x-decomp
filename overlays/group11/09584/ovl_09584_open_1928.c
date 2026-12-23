/* Battle-effect overlay 09584: 0x01B01928..0x01B019FC */
#include "particle_runtime.h"

extern HeapCfg *D_01B00920;
extern HeapMgr D_01B00928;
extern int D_01B00D60;
extern char D_01B02840[];

int func_01B023F0(char *, ...);

int seymour_pyrefly_charge_init(Slot80 *p)
{
    func_01B023F0(D_01B02840, D_01B00D60);
    g_PppCurrentHeapMgr = &D_01B00928;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 5), 1);
    p->pose.position.x = 0.300002009f;
    p->pose.position.y = -29.4997654f;
    p->pose.position.z = 138.99852f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.070596002f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
