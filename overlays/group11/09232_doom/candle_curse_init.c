#include "shared/particle/looping_particle.h"
#include "common.h"

extern float g_curse_part_scale;
extern void *g_target_chr;


s32 doom_target_curse_part1_init(Slot80 *slot) {
    float f;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    Ch_OptposGet(g_target_chr, 0x10, &slot->pose.position);
    f = g_curse_part_scale;
    SetPartAngles(slot, 0, 0, 0);
    SetPartScale(slot, f);
    return 1;
}
