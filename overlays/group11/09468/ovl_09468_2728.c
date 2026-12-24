#include "particle_step.h"
#include "vu0.h"
#include "ovl_09468_node.h"

#include "ovl_resident.h"
#include "p6_overlay.h"
#include "vu0_overlay.h"
extern HeapMgr *g_PppCurrentHeapMgr;
extern float g_pppWorldMatrix[16];
extern float g_pppWorldViewMatrix[16];
extern float g_pppWorldScreenMatrix[16];
extern float g_pppChrScale[4];
extern int g_pppPacketPtr;
extern int g_ego_packet_ptr;

extern void EgoWotPart_cleanup(void *);

void EgoWotPart_draw_cb(void *node, void *unused)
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
        OVL_FADE_FTOI12(tmp, o->col30, o->dst40);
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
        OVL_VEC3_SCALE_INPLACE_F(scale, f, bits);
        sceVu0MulVector(scale, scale, w50->vec130);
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
        EgoWotPart_cleanup(msg);
        o->flags |= 4U;
    }
    g_ego_packet_ptr = g_pppPacketPtr;
    if (g_pppUpdatePaused == 0 && o->partCallbacks != 0) {
        pppCallObjectCallbacks(pobj, o->partCallbacks, o->wF8);
    }
}
