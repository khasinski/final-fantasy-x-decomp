#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_flash_part_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_soul_gather_pos[];
extern int g_filter_alpha;


int mega_death_flash_part4_init(Slot80 *part)
{
    HeapCfg *cfg = g_particle_cfg;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(part, 0x1000, DISC_PTR(PppPdt, parts[4]), 1);
    sceVu0CopyVector(&part->pose.position.x, g_soul_gather_pos);
#ifdef FFX_EFFECT_JP
    f = g_flash_part_scale;
    part->pose.angles[0] = 0;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.angles[3] = 1;
    part->pose.scale[0] = f;
    part->pose.scale[1] = f;
    part->pose.scale[2] = f;
    part->pose.scale[3] = 1.0f;
#else
    part->pose.angles[0] = 0;
    f = g_flash_part_scale;
    part->pose.angles[1] = 0;
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    ((volatile Slot80 *)part)->pose.angles[3] = 1;
    ((volatile Slot80 *)part)->pose.angles[2] = 0;
    ((volatile Slot80 *)part)->pose.scale[3] = 1.0f;
    part->pose.scale[0] = f;
    part->pose.scale[1] = f;
    ((volatile Slot80 *)part)->pose.scale[2] = f; /* DEBT(FAKE): volatile cast steers store order */
#endif
    g_filter_alpha = 0x80;
    return 1;
}
