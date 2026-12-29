#include "shared/ego/node/short_visit.h"
#include "shared/draw/blur/blur_pkt.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"
#include "scene.h"

extern u8 *g_ego_packet_ptr;

extern void op_packet_add_ot_model(void *pkt, s32 qwc, s32 pri, s32 flag);
extern void EgdBlur_free(void *p);

void EgdBlur_visit(EgoShortVisit *arg0) {
    BlurPktParams p;
    void *arg84;
    s32 dbIdx;
    EgdBlurNode *cur;
    float weight;
    float alpha;
    u8 *dbuf;
    u8 *base;

    EgoVisitShortChildren(arg0);

    if (!(arg0->done & 1)) {
        return;
    }

    cur = (EgdBlurNode *)arg0->cur;
    if (!(cur->flags & 1)) {
        return;
    }

    if (cur->h26 != 0) {
        weight = (cur->f1C - (float)cur->h26) / cur->f1C;
        cur->h26--;
    } else if (cur->h24 != 0) {
        cur->h24--;
        weight = 1.0f;
    } else if (cur->h28 != 0) {
        weight = 1.0f - (cur->f20 - (float)cur->h28) / cur->f20;
        cur->h28--;
    } else {
        cur->flags &= 0xFE;
        if (cur->flags & 2) {
            ego_node_detach(&cur->node);
            arg84 = cur;
            EgdBlur_free(&arg84);
        }
        return;
    }

    alpha = (float)cur->b2A * weight;
    if (alpha > 0.0f) {
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
        base = g_ego_packet_ptr;
        p.frame = *(unsigned long *)(dbuf + (dbIdx & 1) * 40 + 16);
        p.pkt = base + 16;
        p.xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        p.alpha = 68;
        p.pos.x = 255.5f;
        p.pos.y = 111.5f;
        p.col[0] = 128;
        p.col[1] = 128;
        p.col[2] = 128;
        p.col[3] = (u8)(s32)alpha;
        p.zoom = cur->f2C;
        build_blur_pkt(&p);
        op_packet_add_ot_model(base, (u32)(p.pkt - base) >> 4, 4096, 0);
        g_ego_packet_ptr = p.pkt;
    }
}
