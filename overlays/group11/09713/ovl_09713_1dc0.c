/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01008..0x01B01058 (destroy callback, 1 function).
 * Also covers identical destroy callbacks at 0x01B011E8, 0x01B014E0, 0x01B01808.
 */
#include "common.h"
#include "externs.h"



int yu_yevon_s1_spirit2_close(void *o)
{
    func_01B020A0(D_01B02B78, g_effect_frame);
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(o);
    return 1;
}
