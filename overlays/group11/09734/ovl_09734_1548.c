#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"

extern float g_curse_part_scale;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;


s32 doom_target_curse_part1_init(Slot80 *slot) {
    float f;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    Ch_OptposGet(g_target_chr, 0x10, &slot->pose.position);
    f = g_curse_part_scale;
    slot->pose.angles[0] = 0;
    slot->pose.angles[1] = 0;
    slot->pose.angles[2] = 0;
    slot->pose.angles[3] = 1;
    slot->pose.scale[0] = f;
    slot->pose.scale[1] = f;
    slot->pose.scale[2] = f;
    slot->pose.scale[3] = 1.0f;
    return 1;
}
