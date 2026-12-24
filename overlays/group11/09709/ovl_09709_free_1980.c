#include "particle_runtime.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_swimmove_close[];
void sceVu0MulMatrix(void *, void *, void *);
int effect_debug_log(char *, ...);

int macalania_spring2_swimmove_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swimmove_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
