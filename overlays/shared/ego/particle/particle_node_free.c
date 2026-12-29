#include "shared/ego/effect_scheduler.h"
#include "shared/particle/particle_resource_bindings.h"

/* F2 TU rank 136: EgoNdPart destructor. Compiled with -O0. */

void EgoCtrl_detach(EgoPartRef *a);

void EgoNdPart_free(EgoPartRef *msg)
{
    g_PppCurrentHeapMgr = msg->obj->heap;
    _pppAllFreePObject(&msg->obj->particle);
    EgoCtrl_detach(msg);
}
