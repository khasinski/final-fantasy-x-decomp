#include "p6_short_visit.h"
#include "particle_node.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "p6_overlay.h"
extern HeapMgr *D_006A3924;
extern float D_006A3930[16];
extern float D_006A39B0[16];
extern float D_006A3AB0[16];
extern float D_006A3BB0[4];
extern int D_006A3BCC;
extern int D_01B00048;

extern void func_01B04618(void *);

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
        if (D_006A3BC4 == 0) {
            o->delay--;
        }
        return;
    }
    if (D_006A3BC4 == 0) {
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
    D_006A3BB0[0] = 1.0f;
    D_006A3BB0[1] = 1.0f;
    D_006A3BB0[2] = 1.0f;
    D_006A3BB0[3] = 1.0f;
    func_002DD0B0(scale, o->pos20);
    func_002DD0C0(D_006A3930, o->owner->mtx);
    func_002DD068(&D_006A3930[0], &D_006A3930[0], scale[0]);
    func_002DD068(&D_006A3930[4], &D_006A3930[4], scale[1]);
    func_002DD068(&D_006A3930[8], &D_006A3930[8], scale[2]);
    {
        Transform *owner = o->owner;
        float f = owner->f13C;
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(scale) : "memory");
        __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(scale) : "memory");
        __asm__ volatile("qmtc2 %0, $vf30" : : "r"(f));
        __asm__ volatile("vmulx.xyz $vf29xyz, $vf31xyz, $vf30x");
        __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(scale) : "memory");
        func_002DD050(scale, scale, owner->vec130);
    }
    scale[3] = 1.0f;
    func_002DD0B0(o->particle.pose.scale, scale);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3BCC = D_01B00048;
    D_006A3924 = o->mgr;
    if (func_00267FA0(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = o->mgr;
        func_00267530(pobj);
        msg[0] = o;
        func_01B04618(msg);
        o->flags |= 4U;
    }
    D_01B00048 = D_006A3BCC;
    if (D_006A3BC4 == 0 && o->partCallbacks != 0) {
        func_00268610(pobj, o->partCallbacks, o->parameter);
    }
}
