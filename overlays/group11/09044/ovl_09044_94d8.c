#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "opus_subdiv.h"
#include "orbit_particles.h"
#include "opus_draw_packet.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "ovl_globals.h"

typedef union { u_long128 q; float v[4]; } OrbitPoint;

extern u_long128 g_GsEnvInitPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 sceGsSyncPath(s32 a0, s32 a1);
float op_random(float a0);
float op_deg_get(float *a0, float f0, float f1, float f2, float f3);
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
#define FLUSH_ORBIT_PACKET(kick) { \
    p = (u8 *)buf->last_giftag; \
    *(u32 *)p |= 0x8000; \
    p = (u8 *)buf->pkt_start; \
    diff = (s32)((u8 *)buf->pkt_cur - p); \
    p -= 16; \
    MMI_SQ_ZERO(0, p); \
    diff = (diff / 16) + 0x70000000; \
    *(u32 *)p = diff; \
    d2_wait(); \
    kick; \
}

void opus_orbit_particles_draw(OpusOrbitPool *pool, OpusSubdivMesh *emit, ScriptSub *sub, ScriptSub *node_arg, void *mtx1_arg, void *mtx2_arg, s32 flag)
{
    OpusDrawScratch *buf;
    OpusOrbitParticle *pt;
    u32 i;
    u8 *p;
    s32 diff;
    u32 nvert;

    buf = (OpusDrawScratch *)op_spr_alloc(0x1300);
    {
        OpusOrbitSetup *setup = &buf->pkt.orbit;
        setup->base.dma_lo = 0x70000004ULL;
        setup->base.dma_hi = 0;
        setup->base.gif_lo = 0x3000000000008001ULL;
        setup->base.gif_hi = 0xEEEEEEEEULL;
        setup->base.alpha_lo = sub->data.draw.mode.alpha.low;
        setup->base.alpha_hi = sub->data.draw.mode.alpha.high;
        setup->base.alpha_reg = 0x42ULL;
        setup->reg30 = g_GsEnvInitPacket[3];
        setup->test_val = 0x3000DULL;
        setup->test_reg = GS_REG_TEST_1;
    }
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)buf | 0x80000000U));
    sceGsSyncPath(0, 0);

    {
        void *v90p = node_arg->pos;
        buf->tags.tag0.u64.lo = 0x2024400000000001ULL;
        buf->tags.tag0.u64.hi = 0x41ULL;

        OVL_LOAD_MATRICES(mtx1_arg, mtx2_arg, v90p);
    }

    if (flag == 0) {
        OpusSubdivTriangle *e = emit->ents;
        s32 acc = 0;

        for (i = 0; (s32)i < emit->count; e++, i++) {
            if (e->b09 != 0) {
                acc += (s32)sub->params[0].w;
                while (acc > 0) {
                    OpusOrbitParticle *p_base = pool->particles;
                    float r;
                    u32 idx = pool->head % pool->count;

                    pt = &p_base[idx];
                    pt->f10 = e->center[0] + op_random(2.0f);
                    pt->velocityX = sub->params[1].xyz[0] * (1.0f / 256.0f);
                    pt->accelerationX = sub->params[1].xyz[1] * (1.0f / 4096.0f);
                    r = op_deg_get(&pt->f08, ((OrbitPoint *)node_arg->pos)->v[1], ((OrbitPoint *)node_arg->pos)->v[2], e->center[1], e->center[2]);
                    pt->f08 = (node_arg->params[0].xyz[0] - node_arg->params[0].xyz[1]) + op_random(2.0f);
                    pt->radiusStep = (sub->params[1].xyz[2] + op_random(sub->params[1].xyz[2] * (1.0f / 64.0f))) * (1.0f / 256.0f);
                    pt->h1C = (s16)(s32)r;
                    pt->angleStep = (s16)((float)(s16)(s32)(sub->params[0].xyz[0] + op_random(sub->params[0].xyz[1])) * (1.0f / 256.0f));
                    MMI_COPY_VEC_V0_MEM(&pt->v20, node_arg->pos);
                    acc -= 256;
                    pool->head++;
                    pt->frames = (u16)(s32)sub->params[1].w;
                }
            }
        }
    }

    OVL_ZERO_2(buf, 0x1020, 0x1030);

    buf->pkt_cur = buf->pkt_start = (uptr)&buf->pkt.orbit.base.gif_lo;
    nvert = 0;
    pt = pool->particles;
    for (i = 0; i < pool->count; i++, pt++) {
        if (pt->frames != 0) {
            u8 *pkt;
            int more;

            if (flag == 0) {
                pt->velocityX += pt->accelerationX;
                pt->frames--;
                pt->f08 += pt->radiusStep;
                pt->f10 += pt->velocityX;
                pt->h1C += pt->angleStep;
                if (pt->frames >= 32) {
                    pt->b02 = 128;
                } else {
                    pt->b02 = (pt->frames * 128) / 32;
                }
            }

            OVL_PUT_ORBIT_POINT(pkt, pt, buf, eff_sin_t);
            pkt += sizeof(OpusDrawPoint);
            nvert++;
            buf->pkt_cur = (uptr)pkt;
            more = (s32)nvert < 32;
            /* DEBT(ORDER): something that uses v0 and v1 stood between the comparison and its branch; it left no code */
            __asm__ volatile("" : : : "$2", "$3");
            if (!more) {
                uptr next;

                FLUSH_ORBIT_PACKET(OVL_GIF_DMA_KICK_AT(p, 0x80000000U));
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
    }
    if (nvert != 0) {
        FLUSH_ORBIT_PACKET(OVL_GIF_DMA_KICK(p));
        buf->total_verts += nvert;
    }
    {
        u32 *st = g_OpDrawStats;
        st[1] += buf->total_verts;
        st[4] += buf->total_verts;
    }
    d2_wait();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
