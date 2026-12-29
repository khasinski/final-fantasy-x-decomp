#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "shared/draw/mesh/subdivided_faces.h"
#include "orbit_particles.h"
#include "packet_draw.h"
#include "vu0.h"
#include "vu0_overlay.h"
#include "shared/battle/resident_globals.h"

typedef union { u_long128 q; float v[4]; } OrbitPoint;

extern u_long128 g_GsEnvInitPacket[];
extern u32 g_OpDrawStats[];

void *op_spr_alloc(s32 size);
u32 sceGsSyncPath(s32 mode, s32 timeout);
float op_random(float range);
float op_deg_get(float *dist, float x0, float y0, float x1, float y1);
void op_gs1_transfer(void);
void op_spr_free(s32 size);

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
    dmaWaitGif(); \
    kick; \
}

void opus_orbit_particles_draw(OpusOrbitPool *pool, OpusSubdivMesh *mesh, ScriptSub *sub, ScriptSub *centerSub, void *model, void *screen, s32 paused)
{
    OpusDrawScratch *buf;
    OpusOrbitParticle *particle;
    u32 i;
    u8 *p;
    s32 diff;
    u32 vertices;

    buf = (OpusDrawScratch *)op_spr_alloc(0x1300);
    {
        OpusOrbitSetup *setup = &buf->pkt.orbit;
        setup->base.dma_lo = 0x70000004ULL;
        setup->base.dma_hi = 0;
        setup->base.gif_lo = 0x3000000000008001ULL;
        setup->base.gif_hi = 0xEEEEEEEEULL;
        setup->base.alpha_lo = sub->data.draw.mode.alpha.low;
        setup->base.alpha_hi = sub->data.draw.mode.alpha.high;
        setup->base.alpha_reg = GS_REG_ALPHA_1;
        setup->zbuf = g_GsEnvInitPacket[3];
        setup->test = 0x3000DULL;
        setup->testRegister = GS_REG_TEST_1;
    }
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)buf | 0x80000000U));
    sceGsSyncPath(0, 0);

    {
        void *position = centerSub->pos;
        buf->tags.tag0.u64.lo = 0x2024400000000001ULL;
        buf->tags.tag0.u64.hi = 0x41ULL;

        OVL_LOAD_MATRICES(model, screen, position);
    }

    if (paused == 0) {
        OpusSubdivTriangle *face = mesh->ents;
        s32 pending = 0;

        for (i = 0; (s32)i < mesh->count; face++, i++) {
            if (face->fading != 0) {
                pending += (s32)sub->params[0].w;
                while (pending > 0) {
                    OpusOrbitParticle *particles = pool->particles;
                    float angle;
                    u32 index = pool->head % pool->count;

                    particle = &particles[index];
                    particle->offsetX = face->center[0] + op_random(2.0f);
                    particle->velocityX = sub->params[1].xyz[0] * (1.0f / 256.0f);
                    particle->accelerationX = sub->params[1].xyz[1] * (1.0f / 4096.0f);
                    angle = op_deg_get(&particle->radius, ((OrbitPoint *)centerSub->pos)->v[1], ((OrbitPoint *)centerSub->pos)->v[2], face->center[1], face->center[2]);
                    particle->radius = (centerSub->params[0].xyz[0] - centerSub->params[0].xyz[1]) + op_random(2.0f);
                    particle->radiusStep = (sub->params[1].xyz[2] + op_random(sub->params[1].xyz[2] * (1.0f / 64.0f))) * (1.0f / 256.0f);
                    particle->angle = (s16)(s32)angle;
                    particle->angleStep = (s16)((float)(s16)(s32)(sub->params[0].xyz[0] + op_random(sub->params[0].xyz[1])) * (1.0f / 256.0f));
                    MMI_COPY_VEC_V0_MEM(&particle->center, centerSub->pos);
                    pending -= 256;
                    pool->head++;
                    particle->frames = (u16)(s32)sub->params[1].w;
                }
            }
        }
    }

    OVL_ZERO_2(buf, 0x1020, 0x1030);

    buf->pkt_cur = buf->pkt_start = (uptr)&buf->pkt.orbit.base.gif_lo;
    vertices = 0;
    particle = pool->particles;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->frames != 0) {
            u8 *pkt;
            int more;

            if (paused == 0) {
                particle->velocityX += particle->accelerationX;
                particle->frames--;
                particle->radius += particle->radiusStep;
                particle->offsetX += particle->velocityX;
                particle->angle += particle->angleStep;
                if (particle->frames >= 32) {
                    particle->alpha = 128;
                } else {
                    particle->alpha = (particle->frames * 128) / 32;
                }
            }

            OVL_PUT_ORBIT_POINT(pkt, particle, buf, eff_sin_t);
            pkt += sizeof(OpusDrawPoint);
            vertices++;
            buf->pkt_cur = (uptr)pkt;
            more = (s32)vertices < 32;
            /* DEBT(ORDER): something that uses v0 and v1 stood between the comparison and its branch; it left no code */
            __asm__ volatile("" : : : "$2", "$3");
            if (!more) {
                uptr next;

                FLUSH_ORBIT_PACKET(OVL_GIF_DMA_KICK_AT(p, 0x80000000U));
                diff = buf->buf_idx;
                buf->total_verts += vertices;
                diff = (diff + 1) & 1;
                buf->buf_idx = diff;
                vertices = 0;
                next = (uptr)(buf->pkt.data + (diff << 11));
                buf->pkt_cur = next;
                buf->pkt_start = next;
            }
        }
    }
    if (vertices != 0) {
        FLUSH_ORBIT_PACKET(OVL_GIF_DMA_KICK(p));
        buf->total_verts += vertices;
    }
    {
        u32 *st = g_OpDrawStats;
        st[1] += buf->total_verts;
        st[4] += buf->total_verts;
    }
    dmaWaitGif();
    op_gs1_transfer();
    op_spr_free(0x1300);
}
