#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_aura_part_scale;
extern void *g_sound_cue_0;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int op_oef2_se_on(void *, int, int);


s32 mega_death_aura_part0_init(Slot80 *s0) {
    float f;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    s0->pose.angles[0] = 0;
    f = g_aura_part_scale;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = f;
    s0->pose.scale[1] = f;
    s0->pose.scale[2] = f;
    s0->pose.scale[3] = 1.0f;
    op_oef2_se_on(g_sound_cue_0, 0x40, 0x100);
    return 1;
}
