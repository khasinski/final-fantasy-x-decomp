#include "externs.h"
extern unsigned char D_01B007B8[];

extern void effect_chr_build_mdc_delhide(void);

int particle_free_pobject_done(void *a0)
{
    g_PppCurrentHeapMgr = D_01B007B8;
    _pppAllFreePObject(a0);
    return 1;
}

int reaper_fade_init(void)
{
    effect_chr_build_mdc_delhide();
    D_01B00AA0 = 1.0f;
    return 1;
}
