#include "particle_runtime.h"

extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern Slot80 D_01B005B0[];

void sahagin_eaten_rock_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00474->parts, 3), 1);
    if (p - D_01B005B0 == 0) {
        p->pose.position.x = 20.4126263f;
        p->pose.position.y = -35.9432526f;
        p->pose.position.z = -142.465393f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x5600;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.412496001f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.position.x = 27.7211189f;
        p->pose.position.y = -26.273674f;
        p->pose.position.z = -184.319473f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.723492026f;
        p->pose.scale[3] = 1.0f;
    }
}
