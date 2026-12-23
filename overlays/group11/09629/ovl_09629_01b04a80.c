#include "p6_short_visit.h"
#include "ovl_resident.h"

typedef struct Ctx4A80 Ctx4A80;

typedef struct EgoChrOvr {
    EgoClass *klass;   /* 0x00 */
    u8 pad04[0x4];
    struct EgoChrOvr *next;  /* 0x08 */
    u8 pad0C[0x4];
    struct EgoChrOvr *child; /* 0x10 */
    u8 pad14[0x6];
    u8 b1A;             /* 0x1A */
    u8 pad1B[0x51];
    u8 *p6C;            /* 0x6C */
    void *p70;          /* 0x70 */
    void *p74;          /* 0x74 */
    s32 w78;            /* 0x78 */
    u8 pad7C[0x1C];
    s32 w98;            /* 0x98 */
    s32 w9C;            /* 0x9C */
    u8 padA0[0x4];
    u16 hA4;            /* 0xA4 */
    u8 padA6[0x4];
    s16 hAA;            /* 0xAA */
} EgoChrOvr;

struct Ctx4A80 {
    EgoChrOvr *cur;      /* 0x00 */
    u8 b04;             /* 0x04 */
    u8 b05;             /* 0x05 */
};

typedef struct DrawParam4A80 {
    s32 w00;            /* 0x00 (sp+0x50) */
    s32 w04;            /* 0x04 (sp+0x54) */
    s16 h08;            /* 0x08 (sp+0x58) */
    s16 pad0A;
    s32 w0C;            /* 0x0C (sp+0x5C) */
    s32 w10;            /* 0x10 (sp+0x60) */
    s32 w14;            /* 0x14 (sp+0x64) */
    s32 w18;            /* 0x18 (sp+0x68) */
    s32 w1C;            /* 0x1C (sp+0x6C) */
    void *p20;          /* 0x20 (sp+0x70) */
    void *p24;          /* 0x24 (sp+0x74) */
    void *p28;          /* 0x28 (sp+0x78) */
    void *p2C;          /* 0x2C (sp+0x7C) */
    s32 pad30;          /* 0x30 (sp+0x80) */
    s32 w34;            /* 0x34 (sp+0x84) */
    s32 w38;            /* 0x38 (sp+0x88) */
    s32 w3C;            /* 0x3C (sp+0x8C) */
    s32 w40;            /* 0x40 (sp+0x90) */
    s32 w44;            /* 0x44 (sp+0x94) */
    u8 pad48[0x28];     /* 0x48..0x6F (sp+0x98..0xBF) */
} DrawParam4A80;

extern s32 g_SgPacketPtr;
extern s32 g_ego_packet_ptr;
extern u8 g_ego_world_screen_mtx[];

int op1_mdc_ref_nolight(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);
extern void EgoChrOvr_free(void *msg);
extern void EgoNode_detach(void *msg);

void EgoChrOvr_visit(Ctx4A80 *a0)
{
    float mat[16];          /* sp+0x00 */
    u8 pad40[0x10];         /* sp+0x40 */
    DrawParam4A80 param;    /* sp+0x50 */
    void *msg1;             /* sp+0xC0 */
    void *msg2;             /* sp+0xC4 */
    EgoChrOvr *s2 = a0->cur;
    EgoChrOvr *s0;

    if (s2->b1A == a0->b05) {
        a0->b04 = 0;
    } else {
        s0 = s2->child;
        while (s0 != s2) {
            a0->cur = s0;
            s0 = s0->next;
            a0->cur->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)a0);
        }
        a0->cur = s2;
        s2->b1A = a0->b05;
        a0->b04 = 1;
    }

    if (!(a0->b04 & 1)) {
        return;
    }

    {
        EgoChrOvr *s1 = a0->cur;
        if (s1->hAA-- > 0) {
            return;
        }

        if (((u8 *)s1)[0x7B] != 0) {
            u8 *p;
            param.w00 = 0x1C;
            param.w1C = 0;
            param.h08 = 0x48;
            param.w0C = 0;
            param.w10 = s1->w98;
            param.w14 = s1->w9C;
            param.w04 = g_SgPacketPtr;
            param.w38 = 0;
            param.w18 = s1->w78;
            param.w3C = 0;
            param.w40 = 0;
            sceVu0MulMatrix(mat, g_ego_world_screen_mtx, s1->p6C + 0xA0);

            p = s1->p6C + 0xA0;
            {
                void *a0_arg = s1->p74;
                void *t1_arg = s1->p70;
                param.w34 = g_ego_packet_ptr;
                param.p20 = mat;
                param.w44 = 0;
                param.p24 = mat;
                param.p28 = mat;
                param.p2C = mat;
                g_ego_packet_ptr = op1_mdc_ref_nolight(a0_arg, &param, p, 0, 0, t1_arg, 0.0f, p);
            }
        }

        if (s1->hA4 & 0x10) {
            msg1 = s1;
            EgoNode_detach(&msg1);
            msg2 = s1;
            EgoChrOvr_free(&msg2);
        }
    }
}
