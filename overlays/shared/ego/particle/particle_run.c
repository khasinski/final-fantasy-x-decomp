#include "shared/ego/effect_scheduler.h"
#include "shared/particle/particle_resource_bindings.h"

/* F2 TU rank 124: run a ppp part on a given heap. Compiled with -O0. */

int ego_ppp_run_part(register HeapMgr *heap, register Slot80 *part, register int flags)
{
    g_PppCurrentHeapMgr = heap;
    return _pppRunPart(part, flags);
}
