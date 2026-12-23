#include "particle_runtime.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern Slot80 D_01B00DA0[];
extern int D_01B01058;
extern char D_01B04138[];

extern int func_01B03408(char *, ...);

void geosgano_escape_s2_ripple_init(Slot80 *p)
{
    int idx;

    func_01B03408(D_01B04138, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007E0->parts, 0), 1);
    idx = p - D_01B00DA0;
    if (idx == 0) {
        p->pose.position.x = 12.0f;
        p->pose.position.y = -11.5f;
        p->pose.position.z = 34.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.06849700212f;
        p->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        p->pose.position.x = -9.0f;
        p->pose.position.y = -12.5f;
        p->pose.position.z = -26.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.06849700212f;
        p->pose.scale[3] = 1.0f;
    }
}
