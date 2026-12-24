#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "opus_subdiv.h"
#include "opus_draw_packet.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u_long64;

typedef struct F4bTriPkt {
    u_long64 tex0_val;
    u_long64 tex0_reg;
    u_long128 tag2;
    OpusDrawVertex v[3];
} F4bTriPkt; /* size 0xB0 */

extern u_long128 g_GsEnvInitPacket[];
extern u_long128 g_OpMdGsEnvPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 sceGsSyncPath(s32 a0, s32 a1);
void op_mul_m(void *dst, void *a, void *b);
void op_gs1_transfer(void);
void op_spr_free(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        goto wait; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
}

/* Closes the packet between buf->pkt_start and buf->pkt_cur and starts its DMA transfer. */
#define FLUSH_TRIANGLES() { \
    p = (u8 *)buf->last_giftag; \
    *(u32 *)p |= 0x8000; \
    p = (u8 *)buf->pkt_start; \
    diff = (s32)((u8 *)buf->pkt_cur - p); \
    p -= 16; \
    MMI_SQ_ZERO(0, p); \
    diff = (diff / 16) + 0x70000000; \
    *(u32 *)p = diff; \
    d2_wait(); \
    OVL_GIF_DMA_KICK(p); \
}

void opus_subdiv_mesh_draw(OpusSubdivMesh *tris, ScriptSub *sub_arg, ScriptSub *node, void *mtx0_arg, void *mtx1_arg, void *mtx2_arg)
{
    ScriptSub *sub = sub_arg;
    void *mtx1 = mtx1_arg;
    void *mtx2 = mtx2_arg;
    OpusDrawScratch *buf;
    u_long128 *t_ce0;
    u_long128 *t_d90;
    OpusDrawScratch *buf2;
    u8 *p;
    s32 diff;

    buf = (OpusDrawScratch *)op_spr_alloc(0x1300);
    {
        OpusDrawSetup *setup = &buf->pkt.setup;
        setup->dma_lo = 0x70000002ULL;
        setup->dma_hi = 0;
        setup->gif_lo = 0x1000000000008001ULL;
        setup->gif_hi = 0xEEEEEEEEULL;
        t_ce0 = g_GsEnvInitPacket;
        t_d90 = g_OpMdGsEnvPacket;
        buf2 = buf;
        setup->alpha_lo = sub->data.draw.mode.alpha.low;
        setup->alpha_hi = sub->data.draw.mode.alpha.high;
        setup->alpha_reg = GS_REG_ALPHA_1;
    }
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)buf | 0x80000000U));
    sceGsSyncPath(0, 0);

    p = (u8 *)&buf->tags;
    ((u_long64 *)p)[0] = 0xB02DC00000000001ULL;
    ((u_long64 *)p)[1] = 0x0412412412EEULL;
    ((u_long128 *)p)[1] = t_ce0[3];
    ((u_long128 *)p)[2] = t_d90[3];
    op_mul_m(buf, mtx2, mtx1);
    OVL_LOAD_MATRICES_LIMITS(mtx0_arg, buf2, node->pos, &buf2->f1200);

    buf->f1200 = node->params[0].xyz[0];
    {
        float diff = node->params[0].xyz[0] - node->params[0].xyz[1];
        if (diff < 0.0f) {
            diff = 0.0f;
        }
        buf->f1204 = diff;
    }
    if (node->params[0].xyz[1] >= 0.1f) {
        buf->f1208 = 128.0f / node->params[0].xyz[1];
    } else {
        buf->f1208 = 0.0f;
    }
    buf->v1210 = *(u_long128 *)node->pos;

    OVL_ZERO_2(buf, 0x1020, 0x1030);

    {
        s32 i;
        OpusSubdivTriangle *tr;
        u32 nvert;
        uptr first;
        register s32 n __asm__("$11"); /* DEBT(REG): the last alpha, then the test for a full packet; $9 without the pin */

        first = (uptr)&buf->pkt.setup.gif_lo;
        buf->pkt_start = first;
        tr = tris->ents;
        buf->pkt_cur = first;
        nvert = 0;
        for (i = 0; i < tris->count; tr++, i++) {
            u8 *pkt;
            OVL_CORNER_DISTANCES_YZ(tr, buf);
            {
                register float r0 __asm__("$f0") = buf->f1200; /* DEBT(REG): the distances get this register without the pin */
                float r1 = buf->f1204;
                float sc = buf->f1208;
                float d0, d1, d2;

                tr->b09 = 0;
                d0 = buf->d0[0];
                if (d0 >= r0) {
                    d0 = 0.0f;
                } else if (d0 <= r1) {
                    d0 = 128.0f;
                } else {
                    d0 = r0 - d0;
                    tr->b09 = 1;
                    d0 *= sc;
                }
                tr->a0 = (s8)(s32)d0;
                d1 = buf->d1[0];
                if (d1 >= r0) {
                    d1 = 0.0f;
                } else if (d1 <= r1) {
                    d1 = 128.0f;
                } else {
                    d1 = r0 - d1;
                    tr->b09 = 1;
                    d1 *= sc;
                }
                tr->a1 = (s8)(s32)d1;
                d2 = buf->d2[0];
                if (d2 >= r0) {
                    d2 = 0.0f;
                } else if (d2 <= r1) {
                    d2 = 128.0f;
                } else {
                    d2 = r0 - d2;
                    tr->b09 = 1;
                    d2 *= sc;
                }
                n = (s32)d2;
                tr->a2 = n;
            }

            OVL_PUT_FADED_TRIANGLE(pkt, tr, buf);
            pkt += sizeof(F4bTriPkt);
            nvert++;
            buf->pkt_cur = (uptr)pkt;
            __asm__(""); /* DEBT(ORDER): the cursor is stored before the comparison */
            n = (s32)nvert < 8;
            if (!n) {
                uptr next;

                FLUSH_TRIANGLES();
                diff = buf->buf_idx;
                buf->total_verts += nvert;
                diff = (diff + 1) & 1;
                buf->buf_idx = diff;
                nvert = 0;
                next = (uptr)(buf->pkt.data + (diff << 11));
                buf->pkt_cur = next;
                buf->pkt_start = next;
            }
        }
        if (nvert != 0) {
            FLUSH_TRIANGLES();
            buf->total_verts += nvert;
        }
        g_OpDrawStats[1] += buf->total_verts;
        g_OpDrawStats[4] += buf->total_verts;
    }

    d2_wait();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
