#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/particle_slot_pose.h"
#include "common.h"

extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;

void scan_ring_part_init(Slot80 *part)
{
    DISC_WORD(PppPdt) *p = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(part, 0x1000, DISC_PTR(PppPdt, p[0]), 1);
    particle_pose_set(part, 0.0f, 0.0f, 0.0f, 0.13197001f);
}
