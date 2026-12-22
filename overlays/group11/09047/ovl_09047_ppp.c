#include "p6_overlay.h"
#include "particle_runtime.h"

/* F2 TU rank 18: particle (ppp) effect element. Compiled with -O0.
 * The TU's third function (func_01B0AE50) uses VU0 macro instructions (lqc2/vitof0/vdiv/
 * vmulq/vftoi12/sqc2, inline asm in the original) and is not part of this unit. */

void func_01B0B230(EgoStdMat *a);
void func_01B0B258(EgoPartArg *a);

void func_01B0ACD8(register EgoPartArg *a)
{
    EgoNdPart *obj = a->obj;
    EgoFloat4 *scale;

    func_01B0B258(a);
    func_01B0B230(a->transform);
    obj->transform = a->transform;
    obj->heap = a->heap;
    obj->flags = 0;
    obj->delay = 0;
    g_PppCurrentHeapMgr = obj->heap;
    _pppStartPart(&obj->particle, 0x1000, a->res->config.parts[a->idx], 1);
    scale = &a->res->scale[a->idx];
    sceVu0CopyVector(&a->obj->scale, scale);
    obj->context = 0;
    obj->partCallbacks = 0;
}

void func_01B0ADE0(register EgoPartArg *a)
{
    int ret;

    if (!(a->obj->flags & 4)) {
        g_PppCurrentHeapMgr = a->obj->heap;
        _pppAllFreePObject(&a->obj->particle);
    }
    ret = 0;
}
