#include "p6_overlay.h"
#include "particle_runtime.h"

/* F2 TU rank 124: run a ppp part on a given heap. Compiled with -O0. */

int func_01B0B568(register HeapMgr *heap, register Slot80 *part, register int flags)
{
    g_PppCurrentHeapMgr = heap;
    return _pppRunPart(part, flags);
}
