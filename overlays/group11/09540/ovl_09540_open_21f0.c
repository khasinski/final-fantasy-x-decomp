/* Battle-effect overlay 09540: 0x01B021F0..0x01B0232C */
#include "particle_runtime.h"

extern HeapCfg *D_01B00AF4;
extern HeapMgr D_01B00AF8;
extern Slot80 D_01B01DB0[];
extern float D_01B00710[][4];
extern int D_01B01EB4;
extern char D_01B03350[];

int func_01B02FE0(char *, ...);

int func_01B021F0(void)
{
    return 1;
}

int kilika_port_ripple_init(Slot80 *p)
{
    int idx;
    float s;

    func_01B02FE0(D_01B03350, D_01B01EB4);
    idx = p - D_01B01DB0;
    if (idx == 0) {
        float one;
        g_PppCurrentHeapMgr = &D_01B00AF8;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 0), 1);
        s = 0.1875f;
        one = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = one;
    } else {
        float one;
        g_PppCurrentHeapMgr = &D_01B00AF8;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 1), 1);
        s = 0.209500998f;
        one = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = one;
    }
    p->pose.position.x = D_01B00710[idx][0];
    p->pose.position.y = D_01B00710[idx][1];
    p->pose.position.z = D_01B00710[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}
