#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_pos[];


int death_portal_part0_init(Slot80 *s0)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float y;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    sceVu0CopyVector(&s0->pose.position.x, g_reaper_pos);
    y = s0->pose.position.y + 1.0f;
    s0->pose.angles[3] = 1;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.position.y = y;
    s0->pose.angles[2] = 0;
    s0->pose.scale[0] = 0.057000001f;
    s0->pose.scale[1] = 0.057000001f;
    s0->pose.scale[2] = 0.057000001f;
    s0->pose.scale[3] = 1.0f;
    return 1;
}
