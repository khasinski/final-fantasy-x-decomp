#include "shared/ego/effect_scheduler.h"
#include "shared/particle/particle_resource_bindings.h"

/* F2 TU rank 136: EgoNdPart destructor. Compiled with -O0. */

void EgoCtrl_detach(EgoPartRef *a);

void EgoNdPart_free(EgoPartRef *a)
{
    g_PppCurrentHeapMgr = a->obj->heap;
    _pppAllFreePObject(&a->obj->particle);
    EgoCtrl_detach(a);
}
