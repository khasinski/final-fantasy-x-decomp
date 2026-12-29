#include "shared/particle/looping_particle.h"

#ifdef FFX_EFFECT_JP
extern int effect_debug_log(char *, ...);
extern char g_msg_s1_title_init[];
extern int g_effect_frame;
#endif
int title_part0_start(Slot80 *p)
{
    DISC_WORD(PppPdt) *parts;
#ifdef FFX_EFFECT_JP
    effect_debug_log(g_msg_s1_title_init, g_effect_frame);
#endif

    parts = DISC_PTR(DISC_WORD(PppPdt), g_particle_cfg->parts);

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    SetPartPosition(p, -16.0f, -13.0f, 259.0f);
    SetPartAngles(p, 0, 0, 0);
#if defined(FFX_TARGET_INTL) || defined(FFX_EFFECT_JP)
    SetPartScale(p, 0.091646f);
#else
    SetPartScale(p, 0.091646008f);
#endif
    return 1;
}
