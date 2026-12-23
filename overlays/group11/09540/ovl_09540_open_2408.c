/* Battle-effect overlay 09540: 0x01B02408..0x01B0253C */
#include "particle_runtime.h"

extern HeapCfg *D_01B00AF4;
extern HeapMgr D_01B00AF8;
extern Slot80 D_01B01B30[];
extern float D_01B006C0[][4];
extern int D_01B01EB4;
extern char D_01B03380[];

int func_01B02FE0(char *, ...);

int kilika_port_splash_init(Slot80 *p)
{
    int idx;
    float s;

    func_01B02FE0(D_01B03380, D_01B01EB4);
    idx = p - D_01B01B30;
    if (idx == 0) {
        g_PppCurrentHeapMgr = &D_01B00AF8;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 5), 1);
    } else {
        g_PppCurrentHeapMgr = &D_01B00AF8;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00AF4->parts, 6), 1);
    }
    p->pose.position.x = D_01B006C0[idx][0];
    p->pose.position.y = D_01B006C0[idx][1];
    p->pose.position.z = D_01B006C0[idx][2];
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = 0.21875f;
    if (idx == 4) {
        s = 0.131250009f;
    }
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    return 1;
}
