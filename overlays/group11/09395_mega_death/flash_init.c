#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_flash_part_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_soul_gather_pos[];
extern int g_filter_alpha;


int mega_death_flash_part4_init(Slot80 *a0)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[4]), 1);
    sceVu0CopyVector(&a0->pose.position.x, g_soul_gather_pos);
#ifdef FFX_EFFECT_JP
    f = g_flash_part_scale;
    a0->pose.angles[0] = 0;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.angles[3] = 1;
    a0->pose.scale[0] = f;
    a0->pose.scale[1] = f;
    a0->pose.scale[2] = f;
    a0->pose.scale[3] = 1.0f;
#else
    a0->pose.angles[0] = 0;
    f = g_flash_part_scale;
    a0->pose.angles[1] = 0;
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    ((volatile Slot80 *)a0)->pose.angles[3] = 1;
    ((volatile Slot80 *)a0)->pose.angles[2] = 0;
    ((volatile Slot80 *)a0)->pose.scale[3] = 1.0f;
    a0->pose.scale[0] = f;
    a0->pose.scale[1] = f;
    ((volatile Slot80 *)a0)->pose.scale[2] = f; /* DEBT(FAKE): volatile cast steers store order */
#endif
    g_filter_alpha = 0x80;
    return 1;
}
