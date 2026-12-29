#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_scale;
extern float g_aura_scale;
extern float g_aura_offset_y;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_anchor_pos[4];


int reaper_aura_part2_init(Slot80 *p)
{
    HeapCfg *cfg = particle_data;
    DISC_WORD(PppPdt) *arr = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float s;
    float y;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, arr[2]), 1);
    sceVu0CopyVector(&p->pose.position.x, g_reaper_anchor_pos);
    y = g_aura_offset_y;
    s = g_reaper_scale * g_aura_scale;
    p->pose.position.y += y;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
