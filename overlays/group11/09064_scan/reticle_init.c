#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_scan_parts[];

s32 scan_reticle_part_init(Slot80 *p) {
    int idx = p - g_scan_parts;
    if (idx == 0) {
        HeapCfg *cfg = g_particle_cfg;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    } else if (idx == 1) {
        HeapCfg *cfg = g_particle_cfg;
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    }
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.13197001f);
    NO_RESULT;
}
