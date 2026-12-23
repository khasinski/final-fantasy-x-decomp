/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01008..0x01B01058 (destroy callback, 1 function).
 * Also covers identical destroy callbacks at 0x01B011E8, 0x01B014E0, 0x01B01808.
 */
#include "common.h"
#include "externs.h"

extern char D_01B02B78[];

extern int func_01B020A0(const char *, int);
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
int spring_part_close(void *o)
{
    func_01B020A0(D_01B02B78, D_01B008B0);
    g_PppCurrentHeapMgr = D_01B005F8;
    _pppAllFreePObject(o);
    return 1;
}
