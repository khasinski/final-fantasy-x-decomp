#include "shared/particle/looping_particle.h"

extern Slot80 g_rock_parts[];

void sahagin_eaten_rock_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
    if (p - g_rock_parts == 0) {
        SetPartPosition(p, 20.412626f, -35.943253f, -142.4654f);
        SetPartAngles(p, 0, -0x5600, 0);
        SetPartScale(p, 0.412496f);
    } else {
        SetPartPosition(p, 27.721119f, -26.273674f, -184.31947f);
        SetPartAngles(p, 0, 0, 0);
        SetPartScale(p, 0.723492f);
    }
}
