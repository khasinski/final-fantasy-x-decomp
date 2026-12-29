#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "shared/draw/mesh/subdivided_faces.h"
#include "packet_draw.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef unsigned long u_long64;

typedef struct FadedTrianglePacket {
    u_long64 tex0_val;
    u_long64 tex0_reg;
    u_long128 tag2;
    OpusDrawVertex v[3];
} FadedTrianglePacket; /* size 0xB0 */

extern u_long128 g_GsEnvInitPacket[];
extern u_long128 g_OpMdGsEnvPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 sceGsSyncPath(s32 mode, s32 timeout);
void op_mul_m(void *dst, void *a, void *b);
void op_gs1_transfer(void);
void op_spr_free(s32 size);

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
    dmaWaitGif(); \
    OVL_GIF_DMA_KICK(p); \
}

void opus_subdiv_mesh_draw(OpusSubdivMesh *tris, ScriptSub *sub_arg, ScriptSub *node, void *view, void *local, void *screen)
{
    ScriptSub *sub = sub_arg;
    void *mtx1 = local;
    void *mtx2 = screen;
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
    OVL_LOAD_MATRICES_LIMITS(view, buf2, node->pos, &buf2->fadeEnd);

    buf->fadeEnd = node->params[0].xyz[0];
    {
        float diff = node->params[0].xyz[0] - node->params[0].xyz[1];
        if (diff < 0.0f) {
            diff = 0.0f;
        }
        buf->fadeStart = diff;
    }
    if (node->params[0].xyz[1] >= 0.1f) {
        buf->fadeScale = 128.0f / node->params[0].xyz[1];
    } else {
        buf->fadeScale = 0.0f;
    }
    buf->fadeCenter = *(u_long128 *)node->pos;

    OVL_ZERO_2(buf, 0x1020, 0x1030);

    {
        s32 i;
        OpusSubdivTriangle *tr;
        u32 triangles;
        uptr first;
        register s32 n __asm__("$11"); /* DEBT(REG): the last alpha, then the test for a full packet; $9 without the pin */

        first = (uptr)&buf->pkt.setup.gif_lo;
        buf->pkt_start = first;
        tr = tris->ents;
        buf->pkt_cur = first;
        triangles = 0;
        for (i = 0; i < tris->count; tr++, i++) {
            u8 *pkt;
            OVL_CORNER_DISTANCES_YZ(tr, buf);
            {
                register float end __asm__("$f0") = buf->fadeEnd; /* DEBT(REG): the distances get this register without the pin */
                float start = buf->fadeStart;
                float scale = buf->fadeScale;
                float d0, d1, d2;

                tr->fading = 0;
                d0 = buf->d0[0];
                if (d0 >= end) {
                    d0 = 0.0f;
                } else if (d0 <= start) {
                    d0 = 128.0f;
                } else {
                    d0 = end - d0;
                    tr->fading = 1;
                    d0 *= scale;
                }
                tr->alpha0 = (s8)(s32)d0;
                d1 = buf->d1[0];
                if (d1 >= end) {
                    d1 = 0.0f;
                } else if (d1 <= start) {
                    d1 = 128.0f;
                } else {
                    d1 = end - d1;
                    tr->fading = 1;
                    d1 *= scale;
                }
                tr->alpha1 = (s8)(s32)d1;
                d2 = buf->d2[0];
                if (d2 >= end) {
                    d2 = 0.0f;
                } else if (d2 <= start) {
                    d2 = 128.0f;
                } else {
                    d2 = end - d2;
                    tr->fading = 1;
                    d2 *= scale;
                }
                n = (s32)d2;
                tr->alpha2 = n;
            }

            OVL_PUT_FADED_TRIANGLE(pkt, tr, buf);
            pkt += sizeof(FadedTrianglePacket);
            triangles++;
            buf->pkt_cur = (uptr)pkt;
            __asm__(""); /* DEBT(ORDER): the cursor is stored before the comparison */
            n = (s32)triangles < 8;
            if (!n) {
                uptr next;

                FLUSH_TRIANGLES();
                diff = buf->buf_idx;
                buf->total_verts += triangles;
                diff = (diff + 1) & 1;
                buf->buf_idx = diff;
                triangles = 0;
                next = (uptr)(buf->pkt.data + (diff << 11));
                buf->pkt_cur = next;
                buf->pkt_start = next;
            }
        }
        if (triangles != 0) {
            FLUSH_TRIANGLES();
            buf->total_verts += triangles;
        }
        g_OpDrawStats[1] += buf->total_verts;
        g_OpDrawStats[4] += buf->total_verts;
    }

    dmaWaitGif();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
