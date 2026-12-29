#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_pos[];


int candle_portal_part2_init(Slot80 *slot)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts;
    float s;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    _pppStartPart(slot, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
    sceVu0CopyVector(&slot->pose.position.x, g_reaper_pos);
    {
        float y = slot->pose.position.y + 1.0f;
        float f = g_reaper_scale;
        slot->pose.angles[0] = 0;
        slot->pose.angles[1] = 0;
        slot->pose.angles[2] = 0;
        slot->pose.position.y = y;
        slot->pose.angles[3] = 1;
        s = (float)((double)f * 0.057);
    }
    slot->pose.scale[3] = 1.0f;
    slot->pose.scale[2] = slot->pose.scale[1] = slot->pose.scale[0] = s;
    return 1;
}
