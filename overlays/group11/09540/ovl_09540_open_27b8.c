/* Battle-effect overlay 09540: 0x01B027B8..0x01B0289C */
#include "particle_runtime.h"

extern HeapCfg *D_01B00AF4;
extern HeapMgr D_01B00AF8;
extern Slot80 D_01B016B0[];
extern float D_01B00640[][4];
extern int D_01B01EB4;
extern char D_01B033E0[];

int func_01B02FE0(char *, ...);

int kilika_port_smoke_fall_init(Slot80 *p)
{
    int idx;

    func_01B02FE0(D_01B033E0, D_01B01EB4);
    g_PppCurrentHeapMgr = &D_01B00AF8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 3), 1);
    idx = p - D_01B016B0;
    p->pose.position.x = D_01B00640[idx][0];
    p->pose.position.y = D_01B00640[idx][1];
    p->pose.position.z = D_01B00640[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.151501f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
