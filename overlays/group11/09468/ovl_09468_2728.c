#include "particle_step.h"
#include "vu0.h"
#include "ovl_09468_node.h"

#include "ovl_resident.h"
#include "p6_overlay.h"
extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[16];
extern float g_pppWorldViewMatrix[16];
extern float g_pppWorldScreenMatrix[16];
extern float g_pppChrScale[4];
extern int g_pppPacketPtr;
extern int g_ovl_w_48;

extern void fn_ovl_2ce0(void *);

void ovl_09468_2728(void *node, void *unused)
{
    Ovl9468Node *o = node;
    float scale[4];
    int tmp[4];
    Slot80 *pobj = &o->particle;
    Ovl9468Node *msg[1];

    if (o->flags & 2) {
        return;
    }
    if (o->delay > 0) {
        if (g_pppUpdatePaused == 0) {
            o->delay--;
        }
        return;
    }
    op_zbuf_fill(0);
    if (g_pppUpdatePaused == 0) {
        u32 flags = o->flags;
        if (flags & 1) {
        int a2 = o->framesLeft;
        u16 t0 = (u16)o->framesLeft;
        tmp[1] = o->duration;
        tmp[0] = a2;
        __asm__ volatile("lqc2 $vf31, 0(%0)\n"
                         "vitof0.xyzw $vf31xyzw, $vf31xyzw\n"
                         "vdiv Q, $vf31x, $vf31y\n"
                         "lqc2 $vf30, 0(%1)\n"
                         "lqc2 $vf29, 0(%2)\n"
                         "vsub.xyzw $vf30xyzw, $vf30xyzw, $vf29xyzw\n"
                         "vwaitq\n"
                         "vmulq.xyzw $vf30xyzw, $vf30xyzw, Q\n"
                         "vadd.xyzw $vf29xyzw, $vf29xyzw, $vf30xyzw\n"
                         "vftoi12.xyzw $vf29xyzw, $vf29xyzw\n"
                         "sqc2 $vf29, 0(%0)"
                         :
                         : "r"(tmp), "r"(o->col30), "r"(o->dst40)
                         : "memory");
        o->particle.scale[0] = (u16)tmp[0];
        o->particle.scale[1] = (u16)tmp[1];
        o->particle.scale[2] = (u16)tmp[2];
        o->particle.scale[3] = (u16)tmp[3];
        if (a2 == 0) {
            o->flags = flags & ~1U;
        }
        o->framesLeft = t0 - 1;
        }
    }
    g_pppChrScale[0] = 1.0f;
    g_pppChrScale[1] = 1.0f;
    g_pppChrScale[2] = 1.0f;
    g_pppChrScale[3] = 1.0f;
    sceVu0CopyVector(scale, o->pos20);
    sceVu0CopyMatrix(g_pppWorldMatrix, o->owner->mtx);
    sceVu0ScaleVector(&g_pppWorldMatrix[0], &g_pppWorldMatrix[0], scale[0]);
    sceVu0ScaleVector(&g_pppWorldMatrix[4], &g_pppWorldMatrix[4], scale[1]);
    sceVu0ScaleVector(&g_pppWorldMatrix[8], &g_pppWorldMatrix[8], scale[2]);
    {
        Ovl9468Owner *w50 = o->owner;
        float f = w50->f13C;
        int bits;
        __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                         "lqc2     $vf29, 0(%1)\n"
                         "mfc1     %0, %2\n"
                         "qmtc2    %0, $vf30\n"
                         "vmulx.xyz $vf29xyz, $vf31xyz, $vf30x\n"
                         "sqc2     $vf29, 0(%1)"
                         : "=&r"(bits)
                         : "r"(scale), "f"(f)
                         : "memory");
        sceVu0MulVector(scale, scale, w50->vec130);
    }
    scale[3] = 1.0f;
    sceVu0CopyVector(o->particle.pose.scale, scale);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = g_ovl_w_48;
    g_PppCurrentHeapMgr = o->mgr;
    if (func_00267FA0(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = o->mgr;
        _pppAllFreePObject(pobj);
        msg[0] = o;
        fn_ovl_2ce0(msg);
        o->flags |= 4U;
    }
    g_ovl_w_48 = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->wF8);
    }
}
