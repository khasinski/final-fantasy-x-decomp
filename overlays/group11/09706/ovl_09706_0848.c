#include "looping_particle.h"

int title_part0_start(Slot80 *p)
{
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    SetPartPosition(p, -16.0f, -13.0f, 259.0f);
    SetPartAngles(p, 0, 0, 0);
#ifdef FFX_TARGET_INTL
    SetPartScale(p, 0.091646f);
#else
    SetPartScale(p, 0.091646008f);
#endif
    return 1;
}
