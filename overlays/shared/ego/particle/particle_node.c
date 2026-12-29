#include "shared/ego/effect_scheduler.h"
#include "shared/particle/particle_resource_bindings.h"

/* F2 TU rank 18: particle (ppp) effect element. Compiled with -O0.
 * The TU's third function (func_01B0AE50) uses VU0 macro instructions (lqc2/vitof0/vdiv/
 * vmulq/vftoi12/sqc2, inline asm in the original) and is not part of this unit. */

void EgoNdPart_init_stub(EgoStdMat *a);
void EgoNode_attach(EgoPartArg *a);

void EgoNdPart_init_base(register EgoPartArg *a)
{
    EgoNdPart *obj = a->obj;
    EgoFloat4 *scale;

    EgoNode_attach(a);
    EgoNdPart_init_stub(a->transform);
    obj->transform = a->transform;
    obj->heap = a->heap;
    obj->flags = 0;
    obj->delay = 0;
    g_PppCurrentHeapMgr = obj->heap;
    _pppStartPart(&obj->particle, 0x1000, PARTICLE_PART(a->res->config.parts, a->idx), 1);
    scale = &a->res->scale[a->idx];
    sceVu0CopyVector(&a->obj->scale, scale);
    obj->context = 0;
    obj->partCallbacks = 0;
}

void EgoNdPart_stop(register EgoPartArg *a)
{
    int ret;

    if (!(a->obj->flags & 4)) {
        g_PppCurrentHeapMgr = a->obj->heap;
        _pppAllFreePObject(&a->obj->particle);
    }
    ret = 0;
}
