#include "particle_runtime.h"

extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern Slot80 D_01B009B0[];
extern int D_01B01258;
extern char D_01B04528[];

int func_01B03858(char *, ...);

int geosgano_lake_init(Slot80 *p)
{
    int idx = p - D_01B009B0;

    func_01B03858(D_01B04528, D_01B01258);
    if (idx == 0) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 6), 1);
        p->pose.position.x = -29.72026062f;
        p->pose.position.y = -164.0f;
        p->pose.position.z = 20.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1564950049f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 10), 1);
        p->pose.position.x = -1.720260978f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 44.19155121f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x5000;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1014939994f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
