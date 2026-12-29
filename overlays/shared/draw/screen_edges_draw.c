#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "shared/script/opus/mesh_draw.h"
#include "packet_draw.h"

typedef struct EdgeLineVertices {
    OpusDrawVertex center;
    OpusDrawVertex border;
} EdgeLineVertices;

/* DMA tag, a GIF tag with five A+D writes, then a GIF tag with the lines. */
typedef struct EdgePacket {
    u64 dmaTag;                 /* 0x00 */
    u64 pad08;
    u64 setupTag;               /* 0x10 */
    u64 setupRegisters;
    u64 test, testRegister;     /* 0x20 */
    u64 fixedAlpha, fixedAlphaRegister; /* 0x30 */
    u64 clamp, clampRegister;   /* 0x40 */
    u64 tex0, tex0Register;     /* 0x50 */
    int alphaSelectors, alphaFixed; /* 0x60 */
    int alphaRegister;
    int pad6C;
    u64 linesTag;               /* 0x70 */
    u64 linesRegisters;
    EdgeLineVertices lines[OPUS_EDGE_LINES]; /* 0x80 */
} EdgePacket;

int sceGsSyncPath(int a, int b);
void FlushCache(int a);

void opus_screen_edge_draw(ScriptThread *th, ScriptSub *sub, OpusEdgeLines *lines, float *pos, EdgePacket *pkt)
{
    OpusEdgeLine *line;
    EdgeLineVertices *out;
    int gray;
    int depth;
    int centerAlpha;
    int borderAlpha;
    float px;
    float py;

    pkt->setupTag = 0x5000000000000001LL;
    pkt->setupRegisters = 0xEEEEE;
    pkt->fixedAlpha = sub->data.draw.color.channel[3];
    pkt->fixedAlphaRegister = GS_REG_TEXA;
    pkt->clamp = 5;
    pkt->clampRegister = GS_REG_CLAMP_1;
    pkt->test = 0x7000D;
    pkt->testRegister = GS_REG_TEST_1;
    line = lines->lines;
    out = pkt->lines;
    depth = 0xFFFFFF;
    {
        /* DEBT(REG): Convert the second vertex alpha from f0 before loading the first alpha. */
        register float border __asm__("$f0") = sub->params[1].w;
        float alpha;
        borderAlpha = (int)border;
        pkt->alphaSelectors = sub->data.draw.mode.alpha.low;
        gray = 0x80;
        alpha = sub->params[1].xyz[2];
        centerAlpha = (int)alpha;
    }
    px = pos[0];
    py = pos[1];
    pkt->alphaFixed = sub->data.draw.mode.alpha.high;
    pkt->alphaRegister = GS_REG_ALPHA_1;
    pkt->tex0 = 0x264A21A00LL;
    pkt->tex0Register = GS_REG_TEX0_1;
    {
        int i = 0x73F;
        int paused = th->updatesPaused;
        do {
            if (paused == 0) {
                line->progress += line->progressStep;
                if (line->progress >= 1.0f) {
                    line->progress = 1.0f;
                }
                line->borderProgress += line->borderProgressStep;
                if (line->borderProgress >= 1.0f) {
                    line->borderProgress = 1.0f;
                }
            }
            out->center.point.z = depth;
            out->center.point.f = 0;
            out->center.point.r = gray;
            out->center.point.g = gray;
            out->center.point.b = gray;
            out->center.point.a = centerAlpha;
            out->border.point.z = depth;
            out->border.point.f = 0;
            out->border.point.r = gray;
            out->border.point.g = gray;
            out->border.point.b = gray;
            out->center.s = (line->borderU - line->centerU) * line->progress + line->centerU;
            out->center.t = (line->borderV - line->centerV) * line->progress + line->centerV;
            out->center.q = 1.0f;
            {
                int vx;
                int vy;
                vx = (int)(line->centerX + px);
                vy = (int)(line->centerY + py);
                out->border.s = line->borderU;
                out->border.t = line->borderV;
                out->border.q = 1.0f;
                vx = (u32)vx << 4;
                out->center.point.x = vx;
                vy = (u32)vy << 4;
                out->center.point.y = vy;
                vx = (int)line->borderX;
                vy = (int)line->borderY;
                vx = (u32)vx << 4;
                out->border.point.x = vx;
                vy = (u32)vy << 4;
                out->border.point.y = vy;
            }
            out->border.point.a = borderAlpha;
            line++;
            out++;
        } while (--i >= 0);
        i = (int)((u8 *)out - (u8 *)pkt);
        i >>= 4;
        i += 0x6FFFFFFF;
        pkt->dmaTag = i;
        {
            int verticesPerTag;
            u64 tag;
            i &= 0xFFFF;
            i -= 7;
            verticesPerTag = 6;
            tag = (i / verticesPerTag) | 0x8000;
            pkt->linesRegisters = 0x412412;
            pkt->linesTag = tag | 0x602CC00000000000LL;
        }
    }
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(g_OpDmaGif, pkt);
    sceGsSyncPath(0, 0);
}
