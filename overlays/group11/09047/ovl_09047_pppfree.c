#include "p6_overlay.h"
#include "particle_runtime.h"

/* F2 TU rank 136: EgoNdPart destructor. Compiled with -O0. */

void func_01B0AAB8(EgoPartRef *a);

void EgoNdPart_free(EgoPartRef *a)
{
    g_PppCurrentHeapMgr = a->obj->heap;
    _pppAllFreePObject(&a->obj->particle);
    func_01B0AAB8(a);
}
