#include "p6_short_visit.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct EgoChrOvr EgoChrOvr;

struct EgoChrOvr {
    EgoClass *klass;
    EgoChrOvr *prev;
    EgoChrOvr *next;
    EgoChrOvr *tail;
    EgoChrOvr *head;
    EgoChrOvr *parent;
    u16 nchild;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    u8 f20[0x4C];
    u8 *p6C;
    void *p70;
    void *p74;
    u32 w78;
    u8 pad7C[0x1C];
    s32 w98;
    s32 w9C;
    u8 padA0[4];
    u16 hA4;
    u16 hA6;
    u16 hA8;
    s16 hAA;
};

typedef struct {
    EgoChrOvr *node;
    u8 flag4;
    u8 stamp5;
} CtxD1C8;

typedef struct {
    s32 w00;
    void *p04;
    u16 h08;
    u16 pad0A;
    s32 w0C;
    s32 w10;
    s32 w14;
    u32 w18;
    s32 w1C;
    float *p20;
    float *p24;
    float *p28;
    float *p2C;
    u32 pad30;
    u32 p34;
    void *p38;
    void *p3C;
    s32 w40;
    s32 w44;
    u8 pad48[0x28];
} PktD1C8;

extern u32 D_01B00048;

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);
extern void EgoNode_detach(void *);
extern void func_01B0D1C0(void *);

void EgoChrOvr_visit(CtxD1C8 *s1) {
    float mat[16];
    u8 pad40[0x10];
    PktD1C8 pkt;
    void *mC0[1];
    void *mC4[1];
    EgoChrOvr *s2 = s1->node;
    (void)pad40;

    if (s2->b1A == s1->stamp5) {
        s1->flag4 = 0;
    } else {
        EgoChrOvr *s0 = s2->head;
        while (s0 != s2) {
            s1->node = s0;
            s0 = s0->next;
            s1->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)s1);
        }
        s1->node = s2;
        s2->b1A = s1->stamp5;
        s1->flag4 = 1;
    }

    if (s1->flag4 & 1) {
        EgoChrOvr *n = s1->node;
        if (n->hAA-- <= 0) {
            if (*((u8 *)&n->w78 + 3) != 0) {
                pkt.w00 = 0x1C;
                pkt.w1C = 0;
                pkt.w0C = 0;
                pkt.h08 = 0x48;
                pkt.w10 = n->w98;
                pkt.p04 = g_SgPacketPtr;
                pkt.w14 = n->w9C;
                pkt.p38 = 0;
                pkt.w18 = n->w78;
                pkt.p3C = 0;
                pkt.w40 = 0;
                sceVu0MulMatrix(mat, D_01B00920, n->p6C + 0xA0);

                pkt.p34 = D_01B00048;
                pkt.p20 = mat;
                pkt.w44 = 0;
                pkt.p24 = mat;
                pkt.p28 = mat;
                pkt.p2C = mat;
                D_01B00048 = op1_mdc_ref_nolight(n->p74, &pkt, n->p6C + 0xA0, 0, 0, n->p70, 0.0f, n->f20);
            }
            if (n->hA4 & 0x10) {
                mC0[0] = n;
                EgoNode_detach(mC0);
                mC4[0] = n;
                func_01B0D1C0(mC4);
            }
        }
    }
}
