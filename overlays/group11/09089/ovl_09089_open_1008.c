/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01008..0x01B01058 (destroy callback, 1 function).
 * Also covers identical destroy callbacks at 0x01B011E8, 0x01B014E0, 0x01B01808.
 */
#include "common.h"
#include "externs.h"

extern char g_msg_part_close[];

extern int effect_debug_log(const char *, int);
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
int spring_part_close(void *o)
{
    effect_debug_log(g_msg_part_close, g_effect_frame);
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(o);
    return 1;
}
