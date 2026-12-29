#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern float g_reaper_scale;
extern void * const g_vibrate_bank;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_pos[];

int doom_portal_part2_init(Slot80 *a0)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float s;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
    sceVu0CopyVector(&a0->pose.position.x, g_reaper_pos);
    {
        float y = a0->pose.position.y + 1.0f;
        float f = g_reaper_scale;
#ifdef FFX_EFFECT_JP
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.angles[2] = 0;
        a0->pose.position.y = y;
        a0->pose.angles[3] = 1;
#else
        /* DEBT(REG): Keep one in $2 to avoid an extra move. */
        register int one __asm__("$2") = 1;
        a0->pose.angles[3] = one;
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.position.y = y;
        a0->pose.angles[2] = 0;
#endif
        s = (float)((double)f * 0.057000000000000005);
    }
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = s;
    a0->pose.scale[3] = 1.0f;
    TkSetVibrateStream(7, 0, g_vibrate_bank);
    return 1;
}
