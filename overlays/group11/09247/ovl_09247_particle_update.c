#include "p6_short_visit.h"
#include "particle_node.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "p6_overlay.h"
extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[16];
extern float g_pppWorldViewMatrix[16];
extern float g_pppWorldScreenMatrix[16];
extern float g_pppChrScale[4];
extern int g_pppPacketPtr;
extern int D_01B00048;

extern void EgoNode_detach(void *);

void func_01B04280(Update *ctx)
{
    EffectNode *o = ctx->node;
    float scale[4];
    int framePair[4];
    Slot80 *pobj = &o->particle;
    EffectNode *msg[1];

    if (o->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        /* Visit children from the tail back to the parent sentinel. */
        EffectNode *child = o->tail;
        while (child != o) {
            ctx->node = child;
            child = child->prev;
            ctx->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)ctx);
        }
        ctx->node = o;
        o->tick = ctx->tick;
        ctx->dirty = 1;
    }
    if (!(ctx->dirty & 1)) {
        return;
    }
    if (o->flags & 2) {
        return;
    }
    if (o->delay > 0) {
        if (g_pppUpdatePaused == 0) {
            o->delay--;
        }
        return;
    }
    if (g_pppUpdatePaused == 0) {
        u32 flags = o->flags;
        if (flags & 1) {
            int frames = o->remaining;
            float *color = o->color;
            u16 previous = (u16)o->remaining;
            float *start = o->col30;
            float *end = o->dst40;
            framePair[0] = frames;
            framePair[1] = o->duration;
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
                             "vitof0.xyzw $vf29, $vf29\n"
                             "sqc2 $vf29, 0(%0)"
                             :
                             : "r"(color), "r"(start), "r"(end)
                             : "memory");
            if (frames == 0) {
                o->flags &= ~1U;
            }
            o->remaining = previous - 1;
        }
    }
    o->particle.scale[0] = (int)(o->color[0] * o->modulator->pos20[0]);
    o->particle.scale[1] = (int)(o->color[1] * o->modulator->pos20[1]);
    o->particle.scale[2] = (int)(o->color[2] * o->modulator->pos20[2]);
    o->particle.scale[3] = (int)(o->color[3] * o->modulator->pos20[3]);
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
        Transform *owner = o->owner;
        float f = owner->f13C;
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(scale) : "memory");
        __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(scale) : "memory");
        __asm__ volatile("qmtc2 %0, $vf30" : : "r"(f));
        __asm__ volatile("vmulx.xyz $vf29xyz, $vf31xyz, $vf30x");
        __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(scale) : "memory");
        sceVu0MulVector(scale, scale, owner->vec130);
    }
    scale[3] = 1.0f;
    sceVu0CopyVector(o->particle.pose.scale, scale);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = D_01B00048;
    g_PppCurrentHeapMgr = o->mgr;
    if (_pppRunPart(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = o->mgr;
        _pppAllFreePObject(pobj);
        msg[0] = o;
        EgoNode_detach(msg);
        o->flags |= 4U;
    }
    D_01B00048 = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->parameter);
    }
}
