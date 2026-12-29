#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_curse_part_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;


int doom_target_curse_part1_init(Slot80 *part)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(part, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    Ch_OptposGet(g_target_chr, 0x10, &part->pose.position.x);
    part->pose.angles[0] = 0;
    f = g_curse_part_scale;
    part->pose.angles[3] = 1;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.scale[2] = part->pose.scale[1] = part->pose.scale[0] = f;
    part->pose.scale[3] = 1.0f;
    return 1;
}
