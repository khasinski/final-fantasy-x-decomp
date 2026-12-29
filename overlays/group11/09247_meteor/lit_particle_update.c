#include "shared/ego/node/short_visit.h"
#include "particle_node.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/ego/api.h"
extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[16];
extern float g_pppWorldViewMatrix[16];
extern float g_pppWorldScreenMatrix[16];
extern float g_pppChrScale[4];
extern void *g_pppPacketPtr;
extern void *g_ego_packet_ptr;


void EgoNdPartL_visit(Update *ctx)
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
            EgoVisitShortNode((EgoNode *)ctx->node, (EgoShortVisit *)ctx);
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
            float *start = o->startColor;
            float *end = o->targetColor;
            framePair[0] = frames;
            framePair[1] = o->duration;
            OVL_FADE_FIX12(color, start, end);
            if (frames == 0) {
                o->flags &= ~1U;
            }
            o->remaining = previous - 1;
        }
    }
    o->particle.scale[0] = (int)(o->color[0] * o->modulator->vec[0]);
    o->particle.scale[1] = (int)(o->color[1] * o->modulator->vec[1]);
    o->particle.scale[2] = (int)(o->color[2] * o->modulator->vec[2]);
    o->particle.scale[3] = (int)(o->color[3] * o->modulator->vec[3]);
    g_pppChrScale[0] = 1.0f;
    g_pppChrScale[1] = 1.0f;
    g_pppChrScale[2] = 1.0f;
    g_pppChrScale[3] = 1.0f;
    sceVu0CopyVector(scale, o->vec);
    sceVu0CopyMatrix(g_pppWorldMatrix, o->owner->mtx);
    sceVu0ScaleVector(&g_pppWorldMatrix[0], &g_pppWorldMatrix[0], scale[0]);
    sceVu0ScaleVector(&g_pppWorldMatrix[4], &g_pppWorldMatrix[4], scale[1]);
    sceVu0ScaleVector(&g_pppWorldMatrix[8], &g_pppWorldMatrix[8], scale[2]);
    {
        Transform *owner = o->owner;
        float f = owner->scaleFactor;
        OVL_VEC3_SCALE_SPLIT(scale, scale, f);
        sceVu0MulVector(scale, scale, owner->scale);
    }
    scale[3] = 1.0f;
    sceVu0CopyVector(o->particle.pose.scale, scale);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = g_ego_packet_ptr;
    g_PppCurrentHeapMgr = o->mgr;
    if (_pppRunPart(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = o->mgr;
        _pppAllFreePObject(pobj);
        msg[0] = o;
        EgoNode_detach(msg);
        o->flags |= 4U;
    }
    g_ego_packet_ptr = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->parameter);
    }
}
