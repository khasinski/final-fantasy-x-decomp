#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_curse_part_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;


int doom_target_curse_part1_init(Slot80 *a0)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    Ch_OptposGet(g_target_chr, 0x10, &a0->pose.position.x);
    a0->pose.angles[0] = 0;
    f = g_curse_part_scale;
    a0->pose.angles[3] = 1;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = f;
    a0->pose.scale[3] = 1.0f;
    return 1;
}
