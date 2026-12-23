#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"

extern float D_01B007AC;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern void *D_01B00A3C;


s32 doom_target_curse_part1_init(Slot80 *s0) {
    float f;

    g_PppCurrentHeapMgr = &D_01B00800;
    _pppStartPart(s0, 0x1000, PARTICLE_PART(D_01B007FC->parts, 1), 1);
    Ch_OptposGet(D_01B00A3C, 0x10, &s0->pose.position);
    f = D_01B007AC;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = f;
    s0->pose.scale[1] = f;
    s0->pose.scale[2] = f;
    s0->pose.scale[3] = 1.0f;
    return 1;
}
