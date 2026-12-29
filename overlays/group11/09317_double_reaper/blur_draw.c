#include "shared/ego/node/short_visit.h"
#include "shared/draw/blur/blur_pkt.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "scene.h"

extern u8 *g_ego_packet_ptr;

extern void op_packet_add_ot_model(void *pkt, s32 qwc, s32 pri, s32 flag);
extern void EgdBlur_free(void *p);

void EgdBlur_visit(EgoShortVisit *visit) {
    BlurPktParams packet;
    void *freed;
    s32 bufferIndex;
    EgdBlurNode *blur;
    float weight;
    float alpha;
    u8 *drawBuffers;
    u8 *base;

    EgoVisitShortChildren(visit);

    if (!(visit->done & 1)) {
        return;
    }

    blur = (EgdBlurNode *)visit->cur;
    if (!(blur->flags & EGD_BLUR_ACTIVE)) {
        return;
    }

    if (blur->inLeft != 0) {
        weight = (blur->inFrames - (float)blur->inLeft) / blur->inFrames;
        blur->inLeft--;
    } else if (blur->holdLeft != 0) {
        blur->holdLeft--;
        weight = 1.0f;
    } else if (blur->outLeft != 0) {
        weight = 1.0f - (blur->outFrames - (float)blur->outLeft) / blur->outFrames;
        blur->outLeft--;
    } else {
        blur->flags &= ~EGD_BLUR_ACTIVE;
        if (blur->flags & EGD_BLUR_FREE_AT_END) {
            ego_node_detach(&blur->node);
            freed = blur;
            EgdBlur_free(&freed);
        }
        return;
    }

    alpha = (float)blur->alpha * weight;
    if (alpha > 0.0f) {
        drawBuffers = (u8 *)Sg_GetDBuffDC(&bufferIndex);
        base = g_ego_packet_ptr;
        packet.frame = *(unsigned long *)(drawBuffers + (bufferIndex & 1) * 40 + 16);
        packet.pkt = base + 16;
        packet.xyoff = *(unsigned long *)(drawBuffers + 128);
        packet.ctx = 0;
        packet.alpha = 68;
        packet.pos.x = 255.5f;
        packet.pos.y = 111.5f;
        packet.col[0] = 128;
        packet.col[1] = 128;
        packet.col[2] = 128;
        packet.col[3] = (u8)(s32)alpha;
        packet.zoom = blur->zoom;
        build_blur_pkt(&packet);
        op_packet_add_ot_model(base, (u32)(packet.pkt - base) >> 4, 4096, 0);
        g_ego_packet_ptr = packet.pkt;
    }
}
