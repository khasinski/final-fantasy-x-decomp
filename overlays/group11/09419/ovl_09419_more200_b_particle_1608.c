/* Battle-effect overlay 09419: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"

extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s0_distortion_close[];

int effect_debug_log(char *fmt, ...);

int geosgano_escape_distortion_close(Slot80 *p)
{
    effect_debug_log(g_msg_s0_distortion_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
