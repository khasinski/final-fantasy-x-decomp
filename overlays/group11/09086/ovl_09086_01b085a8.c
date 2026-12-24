#include "p6_short_visit.h"
#include "blur_pkt.h"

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
    u8 b1C;
    u8 pad1D[3];
    float f20;
    s32 w24;
} EgdBlur;

typedef struct Ovl09086Ctx_09086_01b085a8 {
    EgdBlur *cur;
    u8 b04;
    u8 b05;
} Ovl09086Ctx_09086_01b085a8;

extern u8 *g_ego_packet_ptr;

void *Sg_GetDBuffDC(s32 *p);
void op_packet_add_ot_model(void *pkt, u32 qwc, s32 pri, s32 flag);

void EgdBlur_visit(Ovl09086Ctx_09086_01b085a8 *arg0) {
    BlurPktParams p;
    s32 dbIdx;
    EgdBlur *node;
    EgdBlur *s2;
    u8 *dbuf;
    u8 *base;

    node = arg0->cur;
    s2 = node;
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

    if (arg0->cur->b1C != 0) {
        EgdBlur *cur;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
        cur = arg0->cur;
        base = g_ego_packet_ptr;
        p.frame = *(unsigned long *)(dbuf + ((dbIdx + cur->w24) & 1) * 40 + 16);
        p.pkt = base + 16;
        p.xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        p.alpha = 68;
        p.pos.x = 255.5f;
        p.pos.y = 111.5f;
        p.col[0] = 128;
        p.col[1] = 128;
        p.col[2] = 128;
        p.col[3] = cur->b1C;
        p.zoom = cur->f20;
        build_blur_pkt(&p);
        op_packet_add_ot_model(base, (u32)(p.pkt - base) >> 4, 4096, 0);
        g_ego_packet_ptr = p.pkt;
    }
}
