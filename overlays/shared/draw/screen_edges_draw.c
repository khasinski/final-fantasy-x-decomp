#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "shared/script/opus/mesh_draw.h"
#include "packet_draw.h"

typedef struct P3EdgeQuad {
    OpusDrawVertex v[2];
} P3EdgeQuad;

typedef struct P3EdgePkt {
    u64 tag;            /* 0x00 */
    u64 d08;
    u64 d10;
    u64 d18;
    u64 d20;
    u64 d28;
    u64 d30;
    u64 d38;
    u64 d40;
    u64 d48;
    u64 d50;
    u64 d58;
    int w60;
    int w64;
    int w68;
    int pad6C;
    u64 d70;
    u64 d78;
    P3EdgeQuad quad[0x740];     /* 0x80 */
} P3EdgePkt;

int sceGsSyncPath(int a, int b);
void FlushCache(int a);

void opus_screen_edge_draw(ScriptThread *th, ScriptSub *sub, P3Edge *ed, float *pos, P3EdgePkt *pkt)
{
    P3EdgePart *p;
    P3EdgeQuad *q;
    int c80;
    int zval;
    int a0;
    int a1;
    float px;
    float py;

    pkt->d10 = 0x5000000000000001LL;
    pkt->d18 = 0xEEEEE;
    pkt->d30 = sub->data.draw.color.channel[3];
    pkt->d38 = 0x3B;
    pkt->d40 = 5;
    pkt->d48 = GS_REG_CLAMP_1;
    pkt->d20 = 0x7000D;
    pkt->d28 = GS_REG_TEST_1;
    p = ed->part;
    q = pkt->quad;
    zval = 0xFFFFFF;
    {
        /* DEBT(REG): Convert the second vertex alpha from f0 before loading the first alpha. */
        register float f4c __asm__("$f0") = sub->params[1].w;
        float f48;
        a1 = (int)f4c;
        pkt->w60 = sub->data.draw.mode.alpha.low;
        c80 = 0x80;
        f48 = sub->params[1].xyz[2];
        a0 = (int)f48;
    }
    px = pos[0];
    py = pos[1];
    pkt->w64 = sub->data.draw.mode.alpha.high;
    pkt->w68 = GS_REG_ALPHA_1;
    pkt->d50 = 0x264A21A00LL;
    pkt->d58 = GS_REG_TEX0_1;
    {
        int i = 0x73F;
        int paused = th->updatesPaused;
        do {
            if (paused == 0) {
                p->t0 += p->dt0;
                if (p->t0 >= 1.0f) {
                    p->t0 = 1.0f;
                }
                p->t1 += p->dt1;
                if (p->t1 >= 1.0f) {
                    p->t1 = 1.0f;
                }
            }
            q->v[0].point.z = zval;
            q->v[0].point.f = 0;
            q->v[0].point.r = c80;
            q->v[0].point.g = c80;
            q->v[0].point.b = c80;
            q->v[0].point.a = a0;
            q->v[1].point.z = zval;
            q->v[1].point.f = 0;
            q->v[1].point.r = c80;
            q->v[1].point.g = c80;
            q->v[1].point.b = c80;
            q->v[0].s = (p->u - p->dx) * p->t0 + p->dx;
            q->v[0].t = (p->v - p->dy) * p->t0 + p->dy;
            q->v[0].q = 1.0f;
            {
                int vx;
                int vy;
                vx = (int)(p->x + px);
                vy = (int)(p->y + py);
                q->v[1].s = p->u;
                q->v[1].t = p->v;
                q->v[1].q = 1.0f;
                vx = (u32)vx << 4;
                q->v[0].point.x = vx;
                vy = (u32)vy << 4;
                q->v[0].point.y = vy;
                vx = (int)p->x1;
                vy = (int)p->y1;
                vx = (u32)vx << 4;
                q->v[1].point.x = vx;
                vy = (u32)vy << 4;
                q->v[1].point.y = vy;
            }
            q->v[1].point.a = a1;
            p++;
            q++;
        } while (--i >= 0);
        i = (int)((u8 *)q - (u8 *)pkt);
        i >>= 4;
        i += 0x6FFFFFFF;
        pkt->tag = i;
        {
            int qv;
            u64 tag;
            i &= 0xFFFF;
            i -= 7;
            qv = 6;
            tag = (i / qv) | 0x8000;
            pkt->d78 = 0x412412;
            pkt->d70 = tag | 0x602CC00000000000LL;
        }
    }
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, pkt);
    sceGsSyncPath(0, 0);
}
