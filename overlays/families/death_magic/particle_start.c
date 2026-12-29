#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_scale;
extern float g_target_part_scale;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;


int death_fury_ppp_start_part(Slot80 *slot, void *pos)
{
    DISC_WORD(PppPdt) *arr = DISC_PTR(DISC_WORD(PppPdt), particle_data->parts);
    float s;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(slot, 0x1000, DISC_PTR(PppPdt, arr[1]), 1);
    sceVu0CopyVector(&slot->pose.position.x, pos);
    slot->pose.angles[0] = 0;
    s = g_reaper_scale * g_target_part_scale;
    slot->pose.angles[3] = 1;
    slot->pose.scale[3] = 1.0f;
    slot->pose.angles[1] = 0;
    slot->pose.angles[2] = 0;
    slot->pose.scale[0] = s;
    slot->pose.scale[1] = s;
    slot->pose.scale[2] = s;
    return 1;
}
