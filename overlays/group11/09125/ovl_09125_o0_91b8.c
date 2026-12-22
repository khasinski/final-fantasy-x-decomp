#include "particle_step.h"
#include "ffx/script_slot.h"
/* Shared P6 -O0 helper (115 instances): P6 ppp effect update node. */
#include "p6_overlay.h"

extern void *D_01B00048;
extern EgoFloat4 D_006A3930[4];
extern EgoFloat4 D_006A39B0[4];
extern EgoFloat4 D_006A3AB0[4];
extern EgoFloat4 D_006A3BB0;
extern void *D_006A3BCC;

extern void func_01B096B0(EgoIter *it);
extern void func_01B09888(EgoFloat4 *dst, EgoFloat4 *src, float s);
extern int func_01B098D0(HeapMgr *mgr, Slot80 *pobj, int flags);
extern void func_01B09948(EgoNdPart *o);

void func_01B091B8(register EgoIter *it)
{
    EgoNdPart *o = (EgoNdPart *)it->cur;
    Slot80 *pobj = &o->particle;
    EgoFloat4 scl;
    int col[4];
    int dummy;

    func_01B096B0(it);
    if ((it->done & 1) == 0) {
        return;
    }
    if ((o->flags & 2) != 0) {
        return;
    }
    if (o->delay > 0) {
        if (D_006A3BC4 == 0) {
            o->delay--;
        }
        return;
    }
    if (D_006A3BC4 == 0 && (o->flags & 1) != 0) {
        col[0] = o->remaining;
        col[1] = o->duration;
        __asm__ volatile(
            "lqc2 $vf31, 0(%0)\n\t"
            "vitof0.xyzw $vf31, $vf31\n\t"
            "vdiv Q, $vf31x, $vf31y\n\t"
            "lqc2 $vf30, 0(%1)\n\t"
            "lqc2 $vf29, 0(%2)\n\t"
            "vsub.xyzw $vf30, $vf30, $vf29\n\t"
            "vwaitq\n\t"
            "vmulq.xyzw $vf30, $vf30, Q\n\t"
            "vadd.xyzw $vf29, $vf29, $vf30\n\t"
            "vftoi12.xyzw $vf29, $vf29\n\t"
            "sqc2 $vf29, 0(%0)"
            : : "r"(col), "r"(&o->startColor), "r"(&o->targetColor) : "memory");
        o->particle.scale[0] = col[0];
        o->particle.scale[1] = col[1];
        o->particle.scale[2] = col[2];
        o->particle.scale[3] = col[3];
        if (o->remaining == 0) {
            o->flags &= ~1;
        }
        o->remaining--;
    }
    D_006A3BB0.x = 1.0f;
    D_006A3BB0.y = 1.0f;
    D_006A3BB0.z = 1.0f;
    D_006A3BB0.w = 1.0f;
    func_002DD0B0(&scl, &o->scale);
    func_002DD0C0(D_006A3930, o->transform->mA0);
    func_002DD068(&D_006A3930[0], &D_006A3930[0], scl.x);
    func_002DD068(&D_006A3930[1], &D_006A3930[1], scl.y);
    func_002DD068(&D_006A3930[2], &D_006A3930[2], scl.z);
    func_01B09888(&scl, &scl, o->transform->scale.w);
    func_002DD050(&scl, &scl, &o->transform->scale);
    scl.w = 1.0f;
    func_002DD0B0(o->particle.pose.scale, &scl);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3BCC = D_01B00048;
    if (func_01B098D0(o->heap, pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        func_01B09948(o);
        o->flags |= 4;
    }
    D_01B00048 = D_006A3BCC;
    if (D_006A3BC4 == 0 && o->partCallbacks != 0) {
        func_00268610(pobj, o->partCallbacks, o->context);
    }
    dummy = 0;
}
