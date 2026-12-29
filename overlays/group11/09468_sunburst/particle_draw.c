#include "shared/particle/particle_step.h"
#include "vu0.h"
#include "particle_node.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/draw/vu0_overlay.h"
extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[16];
extern float g_pppWorldViewMatrix[16];
extern float g_pppWorldScreenMatrix[16];
extern float g_pppChrScale[4];
extern void *g_pppPacketPtr;
extern void *g_ego_packet_ptr;

extern void EgoWotPart_cleanup(void *);

void EgoWotPart_draw_cb(void *node, void *unused)
{
    EgoWotPart *o = node;
    float scale[4];
    int fade[4];
    Slot80 *pobj = &o->particle;
    EgoWotPartRef msg;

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
            int frames_left = o->remaining;
            u16 frames_left_u16 = (u16)o->remaining;
            fade[1] = o->duration;
            fade[0] = frames_left;
            OVL_FADE_FTOI12(fade, &o->startColor, &o->targetColor);
            o->particle.scale[0] = (u16)fade[0];
            o->particle.scale[1] = (u16)fade[1];
            o->particle.scale[2] = (u16)fade[2];
            o->particle.scale[3] = (u16)fade[3];
            if (frames_left == 0) {
                o->flags = flags & ~1U;
            }
            o->remaining = frames_left_u16 - 1;
        }
    }
    g_pppChrScale[0] = 1.0f;
    g_pppChrScale[1] = 1.0f;
    g_pppChrScale[2] = 1.0f;
    g_pppChrScale[3] = 1.0f;
    sceVu0CopyVector(scale, &o->scale);
    sceVu0CopyMatrix(g_pppWorldMatrix, o->transform->worldMatrix);
    sceVu0ScaleVector(&g_pppWorldMatrix[0], &g_pppWorldMatrix[0], scale[0]);
    sceVu0ScaleVector(&g_pppWorldMatrix[4], &g_pppWorldMatrix[4], scale[1]);
    sceVu0ScaleVector(&g_pppWorldMatrix[8], &g_pppWorldMatrix[8], scale[2]);
    {
        EgoStdMat *transform = o->transform;
        float f = transform->scale.w;
        int bits;
        OVL_VEC3_SCALE_INPLACE_F(scale, f, bits);
        sceVu0MulVector(scale, scale, &transform->scale);
    }
    scale[3] = 1.0f;
    sceVu0CopyVector(o->particle.pose.scale, scale);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_pppPacketPtr = g_ego_packet_ptr;
    g_PppCurrentHeapMgr = o->heap;
    if (_pppRunPart(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = o->heap;
        _pppAllFreePObject(pobj);
        msg.part = o;
        EgoWotPart_cleanup(&msg);
        o->flags |= 4U;
    }
    g_ego_packet_ptr = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->context);
    }
}
