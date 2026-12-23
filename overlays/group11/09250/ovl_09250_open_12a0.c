#include "particle_runtime.h"

extern HeapCfg *D_01B0055C;
extern HeapMgr D_01B00560;
extern Slot80 D_01B00610[];
extern int D_01B00850;
extern char D_01B02AD0[];

extern int func_01B01E48(char *, ...);

int shield_break_smoke_init(Slot80 *p)
{
    func_01B01E48(D_01B02AD0, D_01B00850);
    if (p - D_01B00610 == 0) {
        g_PppCurrentHeapMgr = &D_01B00560;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0055C->parts, 2), 1);
        p->pose.position.x = -13.4999933f;
        p->pose.position.y = -0.400000006f;
        p->pose.position.z = -54.2999954f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.110596001f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &D_01B00560;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0055C->parts, 3), 1);
        p->pose.position.x = -8.69998646f;
        p->pose.position.y = -0.600000024f;
        p->pose.position.z = -74.0999374f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x9600;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.177596003f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
