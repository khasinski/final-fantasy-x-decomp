#include "particle_runtime.h"
#include "ovl_resident.h"

extern float D_01B00798;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern u8 D_01B009C0[];


int candle_portal_part2_init(Slot80 *a0)
{
    HeapCfg *cfg = D_01B007FC;
    DISC_WORD(PppPdt) *parts;
    float s;

    g_PppCurrentHeapMgr = &D_01B00800;
    parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[2]), 1);
    sceVu0CopyVector(&a0->pose.position.x, D_01B009C0);
    {
        float y = a0->pose.position.y + 1.0f;
        float f = D_01B00798;
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.angles[2] = 0;
        a0->pose.position.y = y;
        a0->pose.angles[3] = 1;
        s = (float)((double)f * 0.057);
    }
    a0->pose.scale[3] = 1.0f;
    a0->pose.scale[2] = a0->pose.scale[1] = a0->pose.scale[0] = s;
    return 1;
}
