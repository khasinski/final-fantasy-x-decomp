#include "externs.h"
extern unsigned char g_particle_heap_mgr[];

extern void effect_chr_build_mdc_delhide(void);

int particle_free_pobject_done(void *a0)
{
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(a0);
    return 1;
}

int reaper_fade_init(void)
{
    effect_chr_build_mdc_delhide();
    g_reaper_alpha = 1.0f;
    return 1;
}
