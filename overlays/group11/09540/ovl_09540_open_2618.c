/* Battle-effect overlay 09540: 0x01B02618..0x01B026E0 */
#include "particle_runtime.h"

extern HeapCfg *D_01B00AF4;
extern HeapMgr D_01B00AF8;
extern int D_01B01EB4;
extern char D_01B033B0[];

int func_01B02FE0(char *, ...);

int kilika_port_smoke_all_init(Slot80 *p)
{
    func_01B02FE0(D_01B033B0, D_01B01EB4);
    g_PppCurrentHeapMgr = &D_01B00AF8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 2), 1);
    p->pose.position.x = -179.0f;
    p->pose.position.y = -10.0f;
    p->pose.position.z = 152.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.271800399f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
