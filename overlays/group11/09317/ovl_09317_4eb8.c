#include "p6_short_visit.h"
#include "blur_pkt.h"
#include "ovl_resident.h"

typedef struct EgdBlur {
    EgoClass *klass;
    u32 unk04;
    struct EgdBlur *next;
    u32 unk0C;
    struct EgdBlur *head;
    u32 unk14;
    u16 unk18;
    u8 b1A;
    u8 b1B;
    float f1C;
    float f20;
    s16 h24;
    s16 h26;
    s16 h28;
    u8 b2A;
    u8 b2B;
    float f2C;
} EgdBlur;

typedef struct Ctx4EB8 {
    EgdBlur *cur;
    u8 b04;
    u8 b05;
} Ctx4EB8;

extern u8 *g_ego_packet_ptr;

extern void op_packet_add_ot_model(void *pkt, s32 qwc, s32 pri, s32 flag);
extern void EgdBlur_free(void *p);
extern void EgoNode_detach(void *p);

void EgdBlur_visit(Ctx4EB8 *arg0) {
    BlurPktParams p;
    void *arg80;
    void *arg84;
    s32 dbIdx;
    EgdBlur *s2;
    EgdBlur *cur;
    float weight;
    float alpha;
    u8 *dbuf;
    u8 *base;

    s2 = arg0->cur;
    if (s2->b1A == arg0->b05) {
        arg0->b04 = 0;
    } else {
        EgdBlur *s0 = s2->head;
        while (s0 != s2) {
            arg0->cur = s0;
            s0 = s0->next;
            arg0->cur->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)arg0);
        }
        arg0->cur = s2;
        s2->b1A = arg0->b05;
        arg0->b04 = 1;
    }

    if (!(arg0->b04 & 1)) {
        return;
    }

    cur = arg0->cur;
    if (!(cur->b2B & 1)) {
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
        cur->b2B &= 0xFE;
        if (cur->b2B & 2) {
            arg80 = cur;
            EgoNode_detach(&arg80);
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
