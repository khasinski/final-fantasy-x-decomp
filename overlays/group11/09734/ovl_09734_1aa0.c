#include "particle_runtime.h"
#include "ovl_resident.h"

extern float g_reaper_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_pos[];


int candle_portal_part2_init(Slot80 *a0)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts;
    float s;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
    sceVu0CopyVector(&a0->pose.position.x, g_reaper_pos);
    {
        float y = a0->pose.position.y + 1.0f;
        float f = g_reaper_scale;
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.angles[2] = 0;
        a0->pose.position.y = y;
        a0->pose.angles[3] = 1;
        s = (float)((double)f * 0.057);
    }
    a0->pose.scale[3] = 1.0f;
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = s;
    return 1;
}
