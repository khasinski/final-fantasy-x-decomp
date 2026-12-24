#include "particle_runtime.h"

extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_hamon_close[];
extern int g_effect_frame;
int effect_debug_log(char *fmt, ...);

int macalania_spring3_s1_ripple_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
