#include "particle_step.h"
#include "ffx/script_slot.h"
/* Shared P6 -O0 helper (115 instances): P6 ppp effect update node. */
#include "p6_overlay.h"

extern void *D_01B00048;
extern EgoFloat4 g_pppWorldMatrix[4];
extern EgoFloat4 g_pppWorldViewMatrix[4];
extern EgoFloat4 g_pppWorldScreenMatrix[4];
extern EgoFloat4 g_pppChrScale;
extern void *g_pppPacketPtr;

extern void EgoNode_visit(EgoIter *it);
extern void ego_vec3_scale(EgoFloat4 *dst, EgoFloat4 *src, float s);
extern int ego_ppp_run_part(HeapMgr *mgr, Slot80 *pobj, int flags);
extern void func_01B09948(EgoNdPart *o);

void EgoNdPart_visit(register EgoIter *it)
{
    EgoNdPart *o = (EgoNdPart *)it->cur;
    Slot80 *pobj = &o->particle;
    EgoFloat4 scl;
    int col[4];
    int dummy;

    EgoNode_visit(it);
    if ((it->done & 1) == 0) {
        return;
    }
    if ((o->flags & 2) != 0) {
        return;
    }
    if (o->delay > 0) {
        if (g_pppUpdatePaused == 0) {
            o->delay--;
        }
        return;
    }
    if (g_pppUpdatePaused == 0 && (o->flags & 1) != 0) {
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
    g_pppChrScale.x = 1.0f;
    g_pppChrScale.y = 1.0f;
    g_pppChrScale.z = 1.0f;
    g_pppChrScale.w = 1.0f;
    sceVu0CopyVector(&scl, &o->scale);
    sceVu0CopyMatrix(g_pppWorldMatrix, o->transform->mA0);
    sceVu0ScaleVector(&g_pppWorldMatrix[0], &g_pppWorldMatrix[0], scl.x);
    sceVu0ScaleVector(&g_pppWorldMatrix[1], &g_pppWorldMatrix[1], scl.y);
    sceVu0ScaleVector(&g_pppWorldMatrix[2], &g_pppWorldMatrix[2], scl.z);
    ego_vec3_scale(&scl, &scl, o->transform->scale.w);
    sceVu0MulVector(&scl, &scl, &o->transform->scale);
    scl.w = 1.0f;
    sceVu0CopyVector(o->particle.pose.scale, &scl);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = D_01B00048;
    if (ego_ppp_run_part(o->heap, pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        func_01B09948(o);
        o->flags |= 4;
    }
    D_01B00048 = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->context);
    }
    dummy = 0;
}
