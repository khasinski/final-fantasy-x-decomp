/* tu_304 0x27ed88-0x27f2e8: low; unk_27ED88 (config/tu_map.tsv) */
/* Two parts. The filter callback draws one textured rectangle over the whole picture, with a color, a blend mode and
 * a texture that scrolls and wraps; the packet is sent by the final draw callbacks, after the rest of the effects.
 * The second part, KeBornPtBurst, picks points of a vertex group in order or at random and calls a birth function for
 * each; the point emitters in ke_2803C0.c and ppp_2856F0.c use it. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "vu0.h"
#include "ffx/menu_to_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

void pppDrawFilterScrollInit(U4WrapKey *key, U4WrapPos *w) {
    w->key = key;
    w->y = 0;
    w->x = 0;
}

void pppDrawFilterCon(ScriptWork *base, T6_PrEnt *ctx) {
    U4WrapPos *w = SLOT_WORK(U4WrapPos, base, ctx, 1);

    w->key = 0;
}

void pppDrawFilterCon2(void) {
}

void pppDrawFilterDes(void) {
}

void pppDrawFilterDraw(ScriptWork *base, U4WrapKey *k, T6_PrEnt *ctx)
{
    U4WrapPos *w = SLOT_WORK(U4WrapPos, base, ctx, 1);

    if (w->key == 0) {
        pppDrawFilterScrollInit(k, w);
    }
    pppDrawFilterScrollStep(base, k, ctx);
    pppDrawFilterPacket(base, k, ctx);
}

void pppDrawFilterScrollStep(ScriptWork *base, U4WrapKey *k, T6_PrEnt *ctx)
{
    U4WrapPos *p = SLOT_WORK(U4WrapPos, base, ctx, 1);
    u32 w;
    u32 h;

    p->x += k->dx;
    p->y += k->dy;
    w = k->w << 8;
    h = k->h << 8;
    if (p->x < 0) {
        p->x += w;
    }
    if ((u32)p->x >= w) {
        p->x -= w;
    }
    if (p->y < 0) {
        p->y += h;
    }
    if ((u32)p->y >= h) {
        p->y -= h;
    }
}

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} QW27EED0;
typedef struct {
    QW27EED0 *base;
    QW27EED0 *ptr;
    s32 size;
} PrcPacket27EED0;

extern void prcPacketDataClose(PrcPacket27EED0 *);
extern void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);

void pppDrawFilterPacket(void *base, U4WrapKey *k, T6_PrEnt *ctx)
{
    PrcPacket27EED0 pkt;
    union { u64 d; u32 w; u8 b[4]; } col; /* 8 bytes of frame */
    int tw;
    int th;
    int tbw;
    QW27EED0 *q;
    U4WrapPos *p;
    char *src;

    pkt.base = (QW27EED0 *)g_pppPacketPtr;
    q = pkt.ptr = pkt.base + 1;
    src = SLOT_WORK(char, base, ctx, 0);
    /* Reuse the script pointer for the position slot to keep it live across rcCalcTex0Prm. */
    base = SLOT_WORK(U4WrapPos, base, ctx, 1);
    p = base;
    pkt.size = 0x7FFFFFFF;
    MMI_MUL_COLOR(&col, src, ppvMng->scale);
    rcCalcTex0Prm(k->w, k->h, &tw, &th, &tbw);
    q->d[0] = 0x1000000000000006ULL;
    q->d[1] = 0xE;
    q++;
    q->d[0] = SCE_GS_SET_TEX0(k->tbp0, tbw, SCE_GS_PSMT8, tw, th, 1, 0, k->cbp, SCE_GS_PSMCT32, 0, 0, 1);
    q->d[1] = GS_REG_TEX0_1;
    q++;
    q->w[0] = k->alpha;
    q->w[1] = k->fix;
    q->d[1] = GS_REG_ALPHA_1;
    q++;
    q->w[0] = col.w;
    q->d[1] = 1;
    q->w[1] = 0;
    q++;
    q->d[0] = 0;
    q->d[1] = GS_REG_CLAMP_1;
    q++;
    q->d[0] = 0x3000F;
    q->d[1] = GS_REG_TEST_1;
    q++;
    q->d[0] = 0x131000108ULL;
    q->d[1] = GS_REG_ZBUF_1;
    q++;
    {
        int x = p->x >> 4;
        int y = p->y >> 4;
        int w = k->drawWidth;
        int h = k->drawHeight;
        int sx = 0x6FF8;
        int sy = 0x72F8;

    q->d[0] = 0x40AB400000000001ULL;
    q->d[1] = 0x5353;
    q++;
    q->w[0] = x;
    q->w[1] = y;
    q++;
    q->w[0] = sx;
    q->w[1] = sy;
    q->d[1] = 0;
    q++;
    q->w[0] = x + (w << 4);
    q->w[1] = y + (h << 4);
    q++;
    q->w[0] = 0x8FF8;
    q->w[1] = 0x8CF8;
    q->d[1] = 0;
    q++;
    }
    q->d[0] = 0x1000000000000001ULL;
    q->d[1] = 0xE;
    q++;
    q->d[0] = 0x31000108;
    q->d[1] = GS_REG_ZBUF_1;
    q++;
    pkt.ptr = q;
    prcPacketDataClose(&pkt);
    g_pppPacketPtr = (u8 *)(++pkt.ptr);
    op_func_final_set(pppDrawFilterPacketFinalDraw, pkt.base, 0, 1);
}


void pppDrawFilterPacketFinalDraw(void *packet, void *unused) {
    prcPacketDataDrawPtr(packet);
}

int KeBornPtBurst(ScriptWork *base, const ParticlePointEvent *event, ParticlePointCallback cb, u16 *nextPoint, int groupIndex, int randomOrder, int burstCount)
{
    ScriptWork *out;
    T6_LtGrp *grp;
    T6_LtPt *pts;
    u8 rand_mode = randomOrder;
    u8 count = burstCount;
    int idx;

    pts = base->pts;
    grp = &g_PppCurrentHeapMgr->grp[(s16)groupIndex];
    if (pts == 0) {
        pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
    }
    if (rand_mode != 0) {
        idx = KeVu0RndI() % grp->n;
    } else {
        idx = *nextPoint;
    }
    while (count != 0) {
        cb(base, event, &pts[DISC_PTR(u16, grp->idx)[idx]], &out);
        if (out == 0) {
            return 0;
        }
        if (rand_mode != 0) {
            idx = KeVu0RndI() % grp->n;
        } else {
            idx++;
            if (idx >= grp->n) {
                idx = 0;
            }
        }
        count--;
    }
    *nextPoint = idx;
    return 1;
}
