#include "particle_runtime.h"

extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern Slot80 D_01B00DB0[];
extern int D_01B01258;
extern char D_01B045F8[];

int func_01B03858(char *, ...);

void geosgano_pole_init(Slot80 *p)
{
    int idx;

    func_01B03858(D_01B045F8, D_01B01258);
    idx = p - D_01B00DB0;
    if (idx == 0) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 2), 1);
        p->pose.position.x = -189.7202606f;
        p->pose.position.y = -66.0f;
        p->pose.position.z = -22.80844879f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.295498997f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 3), 1);
        p->pose.position.x = -119.7202606f;
        p->pose.position.y = -42.0f;
        p->pose.position.z = 26.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.5804989934f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 4), 1);
        p->pose.position.x = -175.7202606f;
        p->pose.position.y = -67.0f;
        p->pose.position.z = 48.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.5804989934f;
        p->pose.scale[3] = 1.0f;
    }
}
