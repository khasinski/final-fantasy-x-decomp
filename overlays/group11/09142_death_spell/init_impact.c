#include "shared/particle/particle_resource_bindings.h"

#ifdef FFX_EFFECT_JP
extern void *g_reaper_chr;
#else
extern void * const g_reaper_chr;
#endif
extern float g_placed_impact_offset_z;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_impact_parts[];
extern s32 g_flash_alpha;

extern void Ch_ElemGetPos(void *, s32, void *, void *);

#ifdef FFX_EFFECT_JP
#define IMPACT_SCALE 0.055999998f
#else
#define IMPACT_SCALE 0.056f
#endif

s32 death_impact_part_init(Slot80 *s0)
{
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = g_placed_impact_offset_z * 1000.0f;
    v[3] = 1.0f;
    idx = s0 - g_impact_parts;
    if (idx == 0) {
        HeapCfg *cfg = g_particle_cfg;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
        s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = 0.04f;
        s0->pose.scale[3] = 1.0f;
    } else if (idx == 1) {
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[3]), 1);
        s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = IMPACT_SCALE;
        s0->pose.scale[3] = 1.0f;
        Ch_ElemGetPos(g_reaper_chr, 0x2A, v, &s0->pose.position.x);
        g_flash_alpha = 0x80;
    }
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    return 1;
}
