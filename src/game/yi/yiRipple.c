/* tu_135 0x188d98-0x18aa10: medium; unk_188D98 (config/tu_map.tsv) */
/* Ripple effect over the whole screen (Hamon in the Atel script, which switches it on and sets its wave, color and
 * fade line). The frame is copied to texture memory and drawn again as a grid of 8 by 8 cells whose texture
 * coordinates swing with two sine waves. It runs at the end of the frame, after the movie frame, and only in the
 * normal display mode. Two more functions, a frame capture and an unsent clear packet, are not called. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/ee_regs.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void yiScreff_SendPacket(void *packet, s32 qwc) {
    DmaChannel *channel;

    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    channel = sceDmaGetChan(2);
    sceDmaSync(channel, 0, 0x100);
    channel->chcr.bytes[0] |= 1;
    *(u8 *)(channel) |= DMA_CHCR_TTE;
    channel->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(channel);
    FlushCache(0);
    sceDmaSendN(channel, packet, qwc);
}

void yiScreff_entry(YiRenderWork *s, int a) {
    if (Sg_GetDispMode() == 0) {
        yiScreff_draw(s);
    } else {
        s->rippleFrame = 0;
    }
}

void yiScreff_init(YiRenderWork *s) {
    s->rippleFlags = 0;
}

void yiRender_initfog(YiRenderWork *s) {
    s->ripplePhaseX = 0;
    s->ripplePhaseY = 0;
    s->wC0DF0 = 0;
    s->wC0DF4 = 0;
    s->rippleFadeHeight = 0;
    s->ripplePhaseSpeed = 0.03f;
    s->rippleFrequency = 0.02f;
    s->rippleAmplitude = 0.005f;
    s->rippleFadeDz = 64.0f;
    s->rippleAlpha = 0x60;
    s->rippleR = 0x80;
    s->rippleG = 0x80;
    s->rippleB = 0x80;
}

/* index of the highest set bit among the low 16, or -1 */
s32 yiHighestBit16(s32 value) {
    int ret = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((value >> i) & 1) {
            ret = i + 1; /* the add and the subtraction are both in the original code */
            ret--;
        }
    }
    return ret;
}

typedef struct YiVec4 { /* a vector for VU0, which loads it with lqc2 */
    float x, y, z, w;
} __attribute__((aligned(16))) YiVec4;

extern const YiVec4 g_YiScreffFadeLinePointInit;

float yiScreff_CalcFadeLine(YiRenderWork *s) {
    YiMatrix m;
    YiVec4 v;
    YiVec4 out;

    v = g_YiScreffFadeLinePointInit;
    v.y = -s->rippleFadeHeight;
    m = s->cameraMatrix;
    sceVu0InversMatrix(&m, &m);
    sceVu0ApplyMatrix(&out, &m, &v);
    return (out.y / ((208.0f / s->screenDepth) * 64.0f)) * 208.0f - 208.0f;
}

/* One A+D quadword. It is written through a word pointer, not through the union: the union would alias the float
 * members of YiRenderWork, and the constants of the second packet in yiScreff_draw would be loaded too late. */
static inline void yi_gs_ad(R2Qw *p, u64 val, int reg)
{
    u32 *w = p->w;

    w[0] = (u32)(val & 0xFFFFFFFFULL);
    w[1] = (u32)(val >> 32);
    w[2] = reg;
    w[3] = 0;
}

static inline u32 yi_f2u(float f)
{
    union {
        float f;
        u32 u;
    } c;

    c.f = f;
    return c.u;
}

static inline void yi_gs_tag(R2Qw *p, u32 w0, u32 w1, u32 w2)
{
    p->w[0] = w0;
    p->w[1] = w1;
    p->w[2] = w2;
    p->w[3] = 0;
}

/* The vertices of the last grid column, kept in the scratchpad: one GIF quadword each for RGBAQ, ST and XYZ2. The
 * next strip starts from them. */
typedef struct YiGridColumn {
    R2Qw rgba[9];
    R2Qw st[9];
    R2Qw xyz[9];
} YiGridColumn;


void Sg_MFIFOSync(void);
float fmodf(float x, float y); /* fmodf */

#define YI_TEX0_HI 0x6000000640000000LL
#define YI_TEX0(tbp) ((s64)(int)((tbp) | 0x24120000) | YI_TEX0_HI)

void yiScreff_draw(YiRenderWork *s)
{
    s32 dbuf;
    R2Qw *tag;
    float off;
    int fbp;
    s32 zbp;
    R2Qw *pkt;
    R2Qw *p;
    int n;
    int i;
    int j;
    int tbp;
    u32 xy;
    int xi;
    int yj;
    YiGridColumn *spr;
    float fj;
    float a;
    float b;
    float ph;
    float ph2;
    float step;
    float alpha;
    float u0;
    float tt;
    float ss;

    spr = (YiGridColumn *)EE_SCRATCHPAD;
    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    fbp = 0x30000;
    if (s->rippleFlags & 1) {
        off = yiScreff_CalcFadeLine(s);
    } else {
        fbp = 0x30000; /* DEBT(FAKE): some second arm is needed: without one cse reuses the base of rippleFlags for rippleFrame */
    }
    Sg_GetDBuffDC(&dbuf);
    zbp = 0x60000;
    fbp |= 0x4000;
    if (dbuf & 1) {
        fbp = 0;
    }
    tbp = 0x84000;
    pkt = Sg_PacketGetPtr();
    zbp |= 0x8000;
    yi_gs_tag(pkt, 0x8000, 0x10000000, 0xE);
    p = pkt + 1;
    yi_gs_ad(p++, 0x01080000 | (tbp / 2048), GS_REG_FRAME_1);
    yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    yi_gs_ad(p++, (u64)((s->zbufferAddress >> 11) | 0x01000000) | ((u64)1 << 32), GS_REG_ZBUF_1);
    yi_gs_ad(p++, 0x730000007000LL, GS_REG_XYOFFSET_1);
    yi_gs_ad(p++, 0x44, GS_REG_ALPHA_1);
    yi_gs_ad(p++, 0x20000, GS_REG_TEST_1);
    yiHighestBit16(0x200);
    yiHighestBit16(0x1A0);
    yi_gs_ad(p++, 0x6800080000ALL, 8);
    yi_gs_ad(p++, 0x8000000080LL, 0x3B);
    yi_gs_ad(p++, 0x200, GS_REG_TEX1_1);
    if (s->rippleFrame > 0) {
        yi_gs_ad(p++, YI_TEX0_HI | 0x24A21A00, GS_REG_TEX0_1);
        yi_gs_ad(p++, 0x116, 0);
        yi_gs_ad(p++, 0x3F80000080808080LL, 1);
        yi_gs_ad(p++, 0, 3);
        yi_gs_ad(p++, 0x73007000, 0xD);
        yi_gs_ad(p++, 0x1A002000, 3);
        yi_gs_ad(p++, 0x8D009000, 5);
        yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    }
    yi_gs_ad(p++, YI_TEX0(fbp / 64), GS_REG_TEX0_1);
    if (s->rippleFrame == 0) {
        yi_gs_ad(p++, 0x116, 0);
        yi_gs_ad(p++, 0x3F800000FF808080LL, 1);
    } else {
        yi_gs_ad(p++, 0x156, 0);
        yi_gs_ad(p++, ((s64)s->rippleAlpha << 24) | 0x3F80000000808080LL, 1);
    }
    yi_gs_ad(p++, 0, 3);
    yi_gs_ad(p++, 0x73007000, 0xD);
    yi_gs_ad(p++, 0x1A002000, 3);
    xy = 0x8D009000;
    yi_gs_ad(p++, xy, 5);
    yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket(pkt, n);

    pkt = p;
    yi_gs_tag(p++, 0, 0x10000000, 0xE);
    yi_gs_ad(p++, 0x01080000 | (fbp / 2048), GS_REG_FRAME_1);
    yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    yi_gs_ad(p++, YI_TEX0(tbp / 64), GS_REG_TEX0_1);
    yi_gs_ad(p++, 0x261, GS_REG_TEX1_1);
    step = s->rippleFrequency * 64.0f;
    yi_gs_ad(p++, (u64)s->rippleR | ((u64)s->rippleG << 8) | ((u64)s->rippleB << 16)
                      | 0x80000000 | 0x3F80000000000000LL, 1);
    yi_gs_ad(p++, 0x6800080000ALL, 8);
    n = p - pkt;
    pkt->w[0] |= n - 1;

    i = 0;
    do {
        u0 = (float)(i * 64) * s->rippleFrequency + s->ripplePhaseX;
        b = (float)(i * 64) * (s->rippleFrequency * 3.0f) + -s->ripplePhaseX * 3.0f;
        yi_gs_tag(p, 0, 0x302E4000, 0x512);
        tag = p++;
        a = fmodf(u0, 6.2831855f);
        b = fmodf(b, 6.2831855f);
        if (i == 0) {
            for (j = 0; j < 9; j++) {
                xi = i * 64;
                yj = j * 52;
                xi = xi + 0x700;
                yj = yj + 0x730;
                ss = (float)i * 0.125f;
                tt = (float)j * 0.1015625f;
                ss += sinf(a) * s->rippleAmplitude * alpha;
                tt += sinf(ph) * s->rippleAmplitude * alpha;
                ph += step;
                if (ph > 3.141592653589793) {
                    ph -= 6.283185307179586;
                }
                ph2 = fmodf((float)(j * 52) * (s->rippleFrequency * 3.0f) + -s->ripplePhaseY * 3.0f, 6.2831855f);
                ss += sinf(b) * s->rippleAmplitude / 3.0f * alpha;
                tt += sinf(ph2) * s->rippleAmplitude / 3.0f * alpha;
                ph2 += step;
                if (ph2 > 3.141592653589793) {
                    ph2 -= 6.283185307179586;
                }
                if (ss < 0.0f) {
                    ss = 0.0f;
                }
                if (tt < 0.0f) {
                    tt = 0.0f;
                }
                if (ss > 1.0f) {
                    ss = 1.0f;
                }
                if (tt > 0.8125f) {
                    tt = 0.8125f;
                }
                spr->st[j].w[0] = yi_f2u(ss);
                spr->st[j].w[1] = yi_f2u(tt);
                spr->st[j].w[2] = 0x3F800000;
                if ((s->rippleFlags & 1) && alpha < 1.0f) {
                    spr->rgba[j].w[0] = ((float)s->rippleR - 128.0f) * alpha + 128.0f;
                    spr->rgba[j].w[1] = ((float)s->rippleG - 128.0f) * alpha + 128.0f;
                    spr->rgba[j].w[2] = ((float)s->rippleB - 128.0f) * alpha + 128.0f;
                    spr->rgba[j].w[3] = alpha * 128.0f;
                } else {
                    spr->rgba[j].w[0] = s->rippleR;
                    spr->rgba[j].w[1] = s->rippleG;
                    spr->rgba[j].w[2] = s->rippleB;
                    spr->rgba[j].w[3] = 0x80;
                }
                spr->xyz[j].w[0] = xi * 16;
                spr->xyz[j].w[1] = yj * 16;
                spr->xyz[j].w[3] = 0;
                spr->xyz[j].w[2] = 0;
            }
        }
        u0 = (float)((i + 1) * 64) * s->rippleFrequency + s->ripplePhaseX;
        b = (float)((i + 1) * 64) * (s->rippleFrequency * 3.0f) + -s->ripplePhaseX * 3.0f;
        a = fmodf(u0, 6.2831855f);
        b = fmodf(b, 6.2831855f);
        ph = s->ripplePhaseY;
        ph2 = -ph * 3.0f;
        ph = fmodf(ph, 6.2831855f);
        ph2 = fmodf(ph2, 6.2831855f);
        for (j = 0; j < 9; j++) {
            if (s->rippleFlags & 1) {
                if (!(s->rippleFlags & 2)) {
                    alpha = (float)j * 52.0f;
                    alpha = (alpha + off) * 0.0078125f;
                }
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
            } else {
                alpha = 1.0f;
            }
            fj = (float)j;
            yj = j * 52;
            yj = yj + 0x730;
            xi = (i + 1) * 64;
            xi = xi + 0x700;
            p->w[0] = spr->st[j].w[0];
            p->w[1] = spr->st[j].w[1];
            p->w[2] = spr->st[j].w[2];
            p++;
            p->w[0] = spr->rgba[j].w[0];
            p->w[1] = spr->rgba[j].w[1];
            p->w[2] = spr->rgba[j].w[2];
            p->w[3] = spr->rgba[j].w[3];
            p++;
            p->w[0] = spr->xyz[j].w[0];
            p->w[1] = spr->xyz[j].w[1];
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            ss = ((float)i + 1.0f) * 0.125f;
            tt = fj * 0.1015625f;
            ss += sinf(a) * s->rippleAmplitude * alpha;
            tt += sinf(ph) * s->rippleAmplitude * alpha;
            ph += step;
            if (ph > 3.141592653589793) {
                ph -= 6.283185307179586;
            }
            ss += sinf(b) * s->rippleAmplitude / 3.0f * alpha;
            tt += sinf(ph2) * s->rippleAmplitude / 3.0f * alpha;
            ph2 += step;
            if (ph2 > 3.141592653589793) {
                ph2 -= 6.283185307179586;
            }
            if (ss < 0.0f) {
                ss = 0.0f;
            }
            if (tt < 0.0f) {
                tt = 0.0f;
            }
            if (ss > 1.0f) {
                ss = 1.0f;
            }
            if (tt > 0.8125f) {
                tt = 0.8125f;
            }
            p->w[0] = yi_f2u(ss);
            p->w[1] = yi_f2u(tt);
            p->w[2] = 0x3F800000;
            spr->st[j].w[0] = p->w[0];
            spr->st[j].w[1] = p->w[1];
            spr->st[j].w[2] = p->w[2];
            p++;
            if ((s->rippleFlags & 1) && alpha < 1.0f) {
                p->w[0] = ((float)s->rippleR - 128.0f) * alpha + 128.0f;
                p->w[1] = ((float)s->rippleG - 128.0f) * alpha + 128.0f;
                p->w[2] = ((float)s->rippleB - 128.0f) * alpha + 128.0f;
                p->w[3] = alpha * 128.0f;
            } else {
                p->w[0] = s->rippleR;
                p->w[1] = s->rippleG;
                p->w[2] = s->rippleB;
                p->w[3] = 0x80;
            }
            spr->rgba[j].w[0] = p->w[0];
            spr->rgba[j].w[1] = p->w[1];
            spr->rgba[j].w[2] = p->w[2];
            spr->rgba[j].w[3] = p->w[3];
            p++;
            p->w[0] = xi * 16;
            p->w[1] = yj * 16;
            p->w[2] = 0;
            p->w[3] = 0;
            spr->xyz[j].w[0] = p->w[0];
            spr->xyz[j].w[1] = p->w[1];
            spr->xyz[j].w[2] = p->w[2];
            spr->xyz[j].w[3] = p->w[3];
            p++;
        }
        i++;
        tag->w[0] |= ((p - tag) - 1) / 3;
    } while (i < 8);

    tag = p;
    yi_gs_tag(tag, 0x8000, 0x10000000, 0xE);
    p++;
    yi_gs_ad(p++, 0x0A080000 | (zbp / 2048), GS_REG_FRAME_1);
    yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    yi_gs_ad(p++, (u64)((s->zbufferAddress >> 11) | 0x31000000), GS_REG_ZBUF_1);
    yi_gs_ad(p++, 0x20000, GS_REG_TEST_1);
    yi_gs_ad(p++, 1, 0x45);
    yi_gs_ad(p++, -4, 0x44);
    yiHighestBit16(0x200);
    yiHighestBit16(0x1A0);
    yi_gs_ad(p++, 0x6800080000ALL, 8);
    yi_gs_ad(p++, YI_TEX0(fbp / 64), GS_REG_TEX0_1);
    yi_gs_ad(p++, 0x200, GS_REG_TEX1_1);
    yi_gs_ad(p++, 0x8000000080LL, 0x3B);
    yi_gs_ad(p++, 0x116, 0);
    yi_gs_ad(p++, 0x3F80000080808080LL, 1);
    yi_gs_ad(p++, 0, 3);
    yi_gs_ad(p++, 0x173007000LL, 0xD);
    yi_gs_ad(p++, 0x1A002000, 3);
    yi_gs_ad(p++, 0x18D009000LL, 5);
    yi_gs_ad(p++, 0, GS_REG_TEXFLUSH);
    tag->w[0] |= (p - tag) - 1;

    yi_gs_tag(p, 0x8000, 0x10000000, 0xE);
    tag = p++;
    yi_gs_ad(p++, 0x01080000 | (fbp / 2048), GS_REG_FRAME_1);
    yi_gs_ad(p++, (u64)((s->zbufferAddress >> 11) | 0x31000000), GS_REG_ZBUF_1);
    yi_gs_ad(p++, 0, 0x45);
    yi_gs_ad(p++, 0x20000, GS_REG_TEST_1);
    yi_gs_ad(p++, 0xFFC00FFC00ALL, GS_REG_CLAMP_1);
    tag->w[0] |= (p - tag) - 1;
    yiScreff_SendPacket(pkt, p - pkt);
    sceGsSyncPath(0, 0);
    s->ripplePhaseX += s->ripplePhaseSpeed * 1.5;
    s->rippleFrame++;
    s->ripplePhaseY += s->ripplePhaseSpeed;
    *(u8 *)sceDmaGetChan(2) &= 0xBF;
}

void yiScreff_BuildClearPacket(void)
{
    u32 pkt[64];
    u32 *p1, *p2, *p3, *p4, *p5, *p6, *p7;

    pkt[0] = 0x8008;
    pkt[1] = 0x10000000;
    pkt[2] = 0xE;
    pkt[3] = 0;

    p1 = &pkt[4];
    p1[0] = 0x010800D0;
    p1[1] = 0;
    p1[2] = GS_REG_FRAME_1;
    p1[3] = 0;

    p2 = &pkt[8];
    p2[0] = 0x20000;
    p2[1] = 0;
    p2[2] = GS_REG_TEST_1;
    p2[3] = 0;

    p3 = &pkt[12];
    p3[0] = 6;
    p3[1] = 0;
    p3[2] = 0;
    p3[3] = 0;

    p4 = &pkt[16];
    p4[0] = 0x80000000;
    p4[3] = 0;
    p4[2] = 1;
    p4[1] = 0x3F800000;

    p5 = &pkt[20];
    p5[0] = 0x73007000;
    p5[1] = 0;
    p5[2] = 0xD;
    p5[3] = 0;

    p6 = &pkt[24];
    p6[0] = 0x8D009000;
    p6[1] = 0;
    p6[2] = 5;
    p6[3] = 0;

    p7 = &pkt[28];
    p7[0] = 0;
    p7[1] = 0;
    p7[2] = GS_REG_TEXFLUSH;
    p7[3] = 0;
}

typedef struct YiGifQword {
    u32 w[4];
} YiGifQword;

static inline void yi_gif_tag(YiGifQword *p, u32 w0, u32 w1, u32 w2)
{
    p->w[0] = w0;
    p->w[1] = w1;
    p->w[2] = w2;
    p->w[3] = 0;
}

static inline void yi_gif_ad(YiGifQword *p, u64 val, int reg)
{
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

void yiScreff_CaptureFrameAfterDelay(YiRenderWork *s)
{
    s32 dbuf;
    u32 fbp;
    YiGifQword *pkt;
    YiGifQword *p;
    int n;

    if (s->rippleFrame != 10) {
        s->rippleFrame++;
        return;
    }

    Sg_GetDBuffDC(&dbuf);
    fbp = 0x34000;
    if (dbuf & 1) {
        fbp = 0;
    }

    pkt = (YiGifQword *)Sg_PacketGetPtr();
    yi_gif_tag(pkt, 0x8000, 0x10000000, 0xE);
    p = pkt + 1;
    yi_gif_ad(p++, 0x020800D0, GS_REG_FRAME_1);
    {
        YiGifQword *q = p++;
        q->w[0] = 0;
        q->w[1] = 0;
        *(void **)&q->w[2] = (void *)0x3F;
        q->w[3] = 0;
    }
    yi_gif_ad(p++, (u64)((s->zbufferAddress >> 11) | 0x01000000) | ((u64)1 << 32), GS_REG_ZBUF_1);
    yi_gif_ad(p++, 0, 0x45);
    yi_gif_ad(p++, 0x20000, GS_REG_TEST_1);
    {
        int c1 = 1;
        yiHighestBit16(0x200);
        yiHighestBit16(0x1A0);
        yi_gif_ad(p++, 0x68000800005LL, GS_REG_CLAMP_1);
        yi_gif_ad(p++, 0x8000000080LL, 0x3B);
        yi_gif_ad(p++, YI_TEX0(fbp / 64), GS_REG_TEX0_1);
        yi_gif_ad(p++, 0x261, GS_REG_TEX1_1);
        yi_gif_ad(p++, 0x16, 0);
        yi_gif_ad(p++, 0x3F80000080808080LL, c1);
    }
    yi_gif_ad(p++, 0, 2);
    yi_gif_ad(p++, 0x73007000, 0xD);
    yi_gif_ad(p++, 0x3F5000003F800000LL, 2);
    yi_gif_ad(p++, 0x8D009000, 5);
    yi_gif_ad(p++, 0, GS_REG_TEXFLUSH);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket(pkt, n);

    pkt = p;
    yi_gif_tag(pkt, 0x8000, 0x10000000, 0xE);
    p++;
    yi_gif_ad(p++, (s32)(0x01080000 | (fbp / 2048)), GS_REG_FRAME_1);
    yi_gif_ad(p++, 0, 0x45);
    yi_gif_ad(p++, (u64)((s->zbufferAddress >> 11) | 0x31000000), GS_REG_ZBUF_1);
    yi_gif_ad(p++, 0x20000, GS_REG_TEST_1);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket(pkt, n);

    sceGsSyncPath(0, 0);
    s->rippleFrame++;
}
