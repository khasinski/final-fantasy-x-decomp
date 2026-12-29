#include "shared/ego/effect_scheduler.h"
#include "shared/particle/particle_resource_bindings.h"

/* F2 TU rank 18: particle (ppp) effect element. Compiled with -O0.
 * The TU's third function (func_01B0AE50) uses VU0 macro instructions (lqc2/vitof0/vdiv/
 * vmulq/vftoi12/sqc2, inline asm in the original) and is not part of this unit. */

void EgoNdPart_init_stub(EgoStdMat *a);
void EgoNode_attach(EgoPartArg *a);

void EgoNdPart_init_base(register EgoPartArg *msg)
{
    EgoNdPart *obj = msg->obj;
    EgoFloat4 *scale;

    EgoNode_attach(msg);
    EgoNdPart_init_stub(msg->transform);
    obj->transform = msg->transform;
    obj->heap = msg->heap;
    obj->flags = 0;
    obj->delay = 0;
    g_PppCurrentHeapMgr = obj->heap;
    _pppStartPart(&obj->particle, 0x1000, PARTICLE_PART(msg->res->config.parts, msg->idx), 1);
    scale = &msg->res->scale[msg->idx];
    sceVu0CopyVector(&msg->obj->scale, scale);
    obj->context = 0;
    obj->partCallbacks = 0;
}

void EgoNdPart_stop(register EgoPartArg *msg)
{
    int ret;

    if (!(msg->obj->flags & 4)) {
        g_PppCurrentHeapMgr = msg->obj->heap;
        _pppAllFreePObject(&msg->obj->particle);
    }
    ret = 0;
}
