#include "particle_runtime.h"
#include "common.h"

extern HeapCfg *D_01B004F4;
extern HeapMgr D_01B004F8;

void scan_ring_part_init(Slot80 *a0)
{
    DISC_WORD(PppPdt) *p = DISC_PTR(DISC_WORD(PppPdt), D_01B004F4->parts);
    g_PppCurrentHeapMgr = &D_01B004F8;
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, p[0]), 1);
    a0->pose.position.x = 0;
    a0->pose.position.y = 0;
    a0->pose.position.z = 0;
    a0->pose.position.w = 1.0f;
    a0->pose.angles[0] = 0;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.angles[3] = 1;
    a0->pose.scale[0] = 0.13197001f;
    a0->pose.scale[1] = 0.13197001f;
    a0->pose.scale[2] = 0.13197001f;
    a0->pose.scale[3] = 1.0f;
}
