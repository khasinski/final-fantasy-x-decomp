/* Battle-effect overlay 09709: 0x01B00E08..0x01B00EDC */
#include "particle_runtime.h"

extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern int D_01B00A90;
extern char D_01B02538[];

int func_01B02170(char *, ...);

int macalania_spring2_rise_splash_init(Slot80 *p)
{
    func_01B02170(D_01B02538, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 7), 1);
    p->pose.position.x = -44.5499763f;
    p->pose.position.y = -0.00999999978f;
    p->pose.position.z = -0.529996991f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0155570004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
