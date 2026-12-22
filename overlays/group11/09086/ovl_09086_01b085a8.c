#include "common.h"
#include "blur_pkt.h"

typedef struct Ovl09086Node_09086_01b085a8 {
    void **vtable;
    u32 unk04;
    struct Ovl09086Node_09086_01b085a8 *next;
    u32 unk0C;
    struct Ovl09086Node_09086_01b085a8 *head;
    u32 unk14;
    u16 unk18;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 pad1D[3];
    float f20;
    s32 w24;
} Ovl09086Node_09086_01b085a8;

typedef struct Ovl09086Ctx_09086_01b085a8 {
    Ovl09086Node_09086_01b085a8 *cur;
    u8 b04;
    u8 b05;
} Ovl09086Ctx_09086_01b085a8;

extern u8 *D_01B00048;

void *Sg_GetDBuffDC(s32 *p);
void op_packet_add_ot_model(void *pkt, u32 qwc, s32 pri, s32 flag);

void ovl_09086_01b085a8(Ovl09086Ctx_09086_01b085a8 *arg0) {
    BlurPktParams p;
    s32 dbIdx;
    Ovl09086Node_09086_01b085a8 *node;
    Ovl09086Node_09086_01b085a8 *s2;
    u8 *dbuf;
    u8 *base;

    node = arg0->cur;
    s2 = node;
    if (s2->b1A == arg0->b05) {
        arg0->b04 = 0;
    } else {
        Ovl09086Node_09086_01b085a8 *s0 = s2->head;
        while (s0 != s2) {
            arg0->cur = s0;
            s0 = s0->next;
            ((void (*)(Ovl09086Ctx_09086_01b085a8 *))arg0->cur->vtable[7])(arg0);
        }
        arg0->cur = s2;
        s2->b1A = arg0->b05;
        arg0->b04 = 1;
    }

    if (arg0->cur->b1C != 0) {
        Ovl09086Node_09086_01b085a8 *cur;
        dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
        cur = arg0->cur;
        base = D_01B00048;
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
        D_01B00048 = p.pkt;
    }
}
