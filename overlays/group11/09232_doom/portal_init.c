#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern float g_reaper_scale;
extern void * const g_vibrate_bank;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_pos[];

int doom_portal_part2_init(Slot80 *part)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float s;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(part, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
    sceVu0CopyVector(&part->pose.position.x, g_reaper_pos);
    {
        float y = part->pose.position.y + 1.0f;
        float f = g_reaper_scale;
#ifdef FFX_EFFECT_JP
        part->pose.angles[0] = 0;
        part->pose.angles[1] = 0;
        part->pose.angles[2] = 0;
        part->pose.position.y = y;
        part->pose.angles[3] = 1;
#else
        /* DEBT(REG): Keep one in $2 to avoid an extra move. */
        register int one __asm__("$2") = 1;
        part->pose.angles[3] = one;
        part->pose.angles[0] = 0;
        part->pose.angles[1] = 0;
        part->pose.position.y = y;
        part->pose.angles[2] = 0;
#endif
        s = (float)((double)f * 0.057000000000000005);
    }
    part->pose.scale[2] = part->pose.scale[1] = part->pose.scale[0] = s;
    part->pose.scale[3] = 1.0f;
    TkSetVibrateStream(7, 0, g_vibrate_bank);
    return 1;
}
