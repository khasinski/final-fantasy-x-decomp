#include "shared/particle/particle_resource_bindings.h"
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
int effect_debug_log(char *,...);
extern char g_msg_pole_close[];
extern Slot80 g_pole_part;

int sahagin_eaten_pole_close(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_pole_part);
    effect_debug_log(g_msg_pole_close,g_effect_frame);
    return 1;
}
