/* tu_135 0x188d98-0x18aa10: medium; unk_188D98 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void yiScreff_SendPacket(s32 arg0, s32 arg1) {
    DmaChannel *temp_2;

    Sg_MFIFOSync();
    func_002DA610(0, 0);
    temp_2 = sceDmaGetChan(2);
    sceDmaSync(temp_2, 0, 0x100);
    temp_2->chcr.bytes[0] |= 1;
    *(u8 *)(temp_2) |= 0x40;
    temp_2->chcr.bytes[0] &= 0x7F;
    DMA_SET_NORMAL_MODE(temp_2);
    FlushCache(0);
    sceDmaSendN(temp_2, (void *)arg0, arg1);
}

void yiScreff_entry(Sys597F00 *s, int a) {
    if (Sg_GetDispMode() == 0) {
        yiScreff_draw(s);
    } else {
        s->wC0E10 = 0;
    }
}

void yiScreff_init(Sys597F00 *s) {
    s->wC0DE0 = 0;
}

void yiRender_initfog(Sys597F00 *s) {
    s->fC0DE8 = 0;
    s->fC0DEC = 0;
    s->wC0DF0 = 0;
    s->wC0DF4 = 0;
    s->fC0DE4 = 0;
    s->fC0DF8 = 0.03f;
    s->fC0DFC = 0.02f;
    s->fC0E00 = 0.005f;
    s->fC0E04 = 64.0f;
    s->wC0E08 = 0x60;
    s->bC0E0C = 0x80;
    s->bC0E0D = 0x80;
    s->bC0E0E = 0x80;
}

/* DEBT(FAKE): The return reads the index through a second variable pinned to the same register. */
s32 yiHighestBit16(s32 arg0) {
    s32 a0 = arg0;
    s32 var_2;
    s32 var_3;
    /* DEBT(REG): Track the highest set bit in a1, starting at minus one. */
    register s64 var_5 __asm__("$5");
    /* DEBT(REG): Read the signed low word of the index from a1. */
    register s32 ret __asm__("$5");

    var_5 = -1;
    var_3 = 0;
    do {
        var_2 = a0 >> var_3;
        if (var_2 & 1) {
            var_5 = var_3;
        }
        var_2 = var_3 + 1;
        /* DEBT(ORDER): Compute the next index separately before updating v1. */
        __asm__("" :  : "r"(var_2));
        var_3 = var_2;
    } while (var_3 < 0x10);
    return ret;
}

typedef struct YiVec4 { /* DEBT(TYPE): 8-byte aligned float vector (copied with ld/sd) */
    float x, y, z, w;
} __attribute__((aligned(8))) YiVec4;

typedef struct YiMat4 { /* DEBT(TYPE): 8-byte aligned 4x4 matrix (copied with ld/sd) */
    float m[4][4];
} __attribute__((aligned(8))) YiMat4;

extern const YiVec4 g_YiScreffFadeLinePointInit;
void sceVu0InversMatrix(void *dst, void *src);

float yiScreff_CalcFadeLine(Sys597F00 *s) {
    YiMat4 m;
    YiVec4 v;
    YiVec4 out;

    v = g_YiScreffFadeLinePointInit;
    v.y = -s->fC0DE4;
    *(YiMat4 *)&m = *(YiMat4 *)&s->m67F90;
    sceVu0InversMatrix(&m, &m);
    sceVu0ApplyMatrix(&out, &m, &v);
    return (out.y / ((208.0f / s->f68390) * 64.0f)) * 208.0f - 208.0f;
}

static inline void yi_gs_ad(R2Qw *p, u64 val, int reg)
{
    p->w[0] = (u32)(val & 0xFFFFFFFFULL);
    p->w[1] = (u32)(val >> 32);
    p->w[2] = reg;
    p->w[3] = 0;
}

static inline void yi_gs_ad4(R2Qw *p, u32 lo, u32 hi, u32 reg)
{
    p->w[0] = lo;
    p->w[1] = hi;
    p->w[2] = reg;
    p->w[3] = 0;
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

typedef struct YiStq { /* DEBT(TYPE): ST/Q triple of the scratchpad grid (float bits) */
    u32 s, t, q;
    u32 pad;
} YiStq;

typedef struct YiGridV { /* DEBT(TYPE): view of scratchpad vertex j: rgba[9], stq[9], xyz[9] qword arrays */
    u32 rgba[4];
    u8 pad10[0x80];
    YiStq st;
    u8 padA0[0x80];
    u32 xyz[4];
} YiGridV;


void Sg_MFIFOSync(void);
float fmodf(float x, float y); /* fmodf */
#define YI_GRID(j) ((YiGridV *)(spr + (j) * 16))
#define YI_GRID2(j) ((YiGridV *)(spr + ((j) << 4)))

#define YI_TEX0_HI 0x6000000640000000LL
#define YI_TEX0(tbp) ((s64)(int)((tbp) | 0x24120000) | YI_TEX0_HI)

void yiScreff_draw(Sys597F00 *s)
{
    s32 dbuf;
    R2Qw *tag;
    float off;
    int fbp;
    s32 zbp;
    R2Qw *pkt;
    register int c680 asm("$4"); /* DEBT(FAKE): pinned a0 so the clamp w1 (0x680) is loaded late like the target */
    register int eight asm("$11"); /* DEBT(FAKE): pinned t3 so the clamp w2 (8) is loaded early, after the lw t3 reuse */
    R2Qw *p;
    u32 sv; /* DEBT(FAKE): copy of s, only there to build z */
    u32 z; /* DEBT(FAKE): zero for packet 2's tag w0; see the assignment below */
    register u32 k1 asm("$5");
    register u32 k2 asm("$6");
    int n;
    int i;
    int j;
    int tbp;
    u32 xy;
    int xi;
    int yj;
    u8 * spr;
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

    sv = (u32)s;
    spr = (u8 *)0x70000000;
    Sg_MFIFOSync();
    func_002DA610(0, 0);
    fbp = 0x30000;
    if (s->wC0DE0 & 1) {
        off = yiScreff_CalcFadeLine(s);
    } else {
        fbp = 0x30000; /* DEBT(FAKE): redundant else keeps cse from skipping the block */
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
    yi_gs_ad(p++, 0x01080000 | (tbp / 2048), 0x4C);
    yi_gs_ad(p++, 0, 0x3F);
    yi_gs_ad(p++, (u64)((s->w9F1F8 >> 11) | 0x01000000) | ((u64)1 << 32), 0x4E);
    yi_gs_ad(p++, 0x730000007000LL, 0x18);
    yi_gs_ad(p++, 0x44, 0x42);
    yi_gs_ad(p++, 0x20000, 0x47);
    yiHighestBit16(0x200);
    yiHighestBit16(0x1A0);
    yi_gs_ad(p++, 0x6800080000ALL, 8);
    yi_gs_ad(p++, 0x8000000080LL, 0x3B);
    yi_gs_ad(p++, 0x200, 0x14);
    /* DEBT(FAKE): z is always 0 (s ^ s), but only cse2 can see that: sv is copied in an earlier block,
       gcse copy-propagates it to `s ^ s`, cse2 folds it to `z = 0` with a REG_EQUAL note, after gcse's
       constant propagation has run. The packet 2 tag w0 store therefore keeps a dying pseudo through
       sched1 (it ties with the FRAME store and goes first); local-alloc then replaces the single use
       with const 0 and deletes this set, so the tag store is `sw zero`. A plain `z = 0` is
       propagated by gcse and loses the order. */
    z = (u32)s ^ sv;
    if (s->wC0E10 > 0) {
        yi_gs_ad(p++, YI_TEX0_HI | 0x24A21A00, 6);
        yi_gs_ad(p++, 0x116, 0);
        yi_gs_ad(p++, 0x3F80000080808080LL, 1);
        yi_gs_ad(p++, 0, 3);
        yi_gs_ad(p++, 0x73007000, 0xD);
        yi_gs_ad(p++, 0x1A002000, 3);
        yi_gs_ad(p++, 0x8D009000, 5);
        yi_gs_ad(p++, 0, 0x3F);
    }
    yi_gs_ad(p++, YI_TEX0(fbp / 64), 6);
    if (s->wC0E10 == 0) {
        yi_gs_ad(p++, 0x116, 0);
        yi_gs_ad(p++, 0x3F800000FF808080LL, 1);
    } else {
        yi_gs_ad(p++, 0x156, 0);
        yi_gs_ad(p++, ((s64)s->wC0E08 << 24) | 0x3F80000000808080LL, 1);
    }
    yi_gs_ad(p++, 0, 3);
    yi_gs_ad(p++, 0x73007000, 0xD);
    yi_gs_ad(p++, 0x1A002000, 3);
    xy = 0x8D009000;
    yi_gs_ad(p++, xy, 5);
    yi_gs_ad(p++, 0, 0x3F);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket((int)pkt, n);

    pkt = p;
    k1 = 0x10000000;
    k2 = 0xE;
    yi_gs_tag(p++, z, k1, k2);
    yi_gs_ad(p++, 0x01080000 | (fbp / 2048), 0x4C);
    yi_gs_ad(p++, 0, 0x3F);
    yi_gs_ad(p++, YI_TEX0(tbp / 64), 6);
    yi_gs_ad(p++, 0x261, 0x14);
    step = s->fC0DFC * 64.0f;
    eight = 8;
    s->fC0DFC = s->fC0DFC; /* DEBT(FAKE): redundant self-store, shifts gcse/regalloc */
    yi_gs_ad(p++, (u64)s->bC0E0C | ((u64)s->bC0E0D << 8) | ((u64)s->bC0E0E << 16)
                      | 0x80000000 | 0x3F80000000000000LL, 1);
    c680 = 0x680;
    yi_gs_ad4(p++, 0x0080000A, c680, eight);
    n = p - pkt;
    pkt->w[0] |= n - 1;

    i = 0;
    do {
        u0 = (float)(i * 64) * s->fC0DFC + s->fC0DE8;
        b = (float)(i * 64) * (s->fC0DFC * 3.0f) + -s->fC0DE8 * 3.0f;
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
                ss += func_002E89C0(a) * s->fC0E00 * alpha;
                tt += func_002E89C0(ph) * s->fC0E00 * alpha;
                ph += step;
                if (ph > 3.141592653589793) {
                    ph -= 6.283185307179586;
                }
                ph2 = fmodf((float)(j * 52) * (s->fC0DFC * 3.0f) + -s->fC0DEC * 3.0f, 6.2831855f);
                ss += func_002E89C0(b) * s->fC0E00 / 3.0f * alpha;
                tt += func_002E89C0(ph2) * s->fC0E00 / 3.0f * alpha;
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
                YI_GRID(j)->st.s = yi_f2u(ss);
                YI_GRID(j)->st.t = yi_f2u(tt);
                YI_GRID(j)->st.q = 0x3F800000;
                if ((s->wC0DE0 & 1) && alpha < 1.0f) {
                    YI_GRID(j)->rgba[0] = ((float)s->bC0E0C - 128.0f) * alpha + 128.0f;
                    YI_GRID(j)->rgba[1] = ((float)s->bC0E0D - 128.0f) * alpha + 128.0f;
                    YI_GRID(j)->rgba[2] = ((float)s->bC0E0E - 128.0f) * alpha + 128.0f;
                    YI_GRID(j)->rgba[3] = alpha * 128.0f;
                } else {
                    YI_GRID(j)->rgba[0] = s->bC0E0C;
                    YI_GRID(j)->rgba[1] = s->bC0E0D;
                    YI_GRID(j)->rgba[2] = s->bC0E0E;
                    YI_GRID(j)->rgba[3] = 0x80;
                }
                YI_GRID(j)->xyz[0] = xi * 16;
                YI_GRID(j)->xyz[1] = yj * 16;
                YI_GRID(j)->xyz[3] = 0;
                YI_GRID(j)->xyz[2] = 0;
            }
        }
        u0 = (float)((i + 1) * 64) * s->fC0DFC + s->fC0DE8;
        b = (float)((i + 1) * 64) * (s->fC0DFC * 3.0f) + -s->fC0DE8 * 3.0f;
        a = fmodf(u0, 6.2831855f);
        b = fmodf(b, 6.2831855f);
        ph = s->fC0DEC;
        ph2 = -ph * 3.0f;
        ph = fmodf(ph, 6.2831855f);
        ph2 = fmodf(ph2, 6.2831855f);
        for (j = 0; j < 9; j++) {
            if (s->wC0DE0 & 1) {
                if (!(s->wC0DE0 & 2)) {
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
            ((YiStq *)p)->s = YI_GRID2(j)->st.s;
            ((YiStq *)p)->t = YI_GRID2(j)->st.t;
            ((YiStq *)p)->q = YI_GRID2(j)->st.q;
            p++;
            p->w[0] = YI_GRID2(j)->rgba[0];
            p->w[1] = YI_GRID2(j)->rgba[1];
            p->w[2] = YI_GRID2(j)->rgba[2];
            p->w[3] = YI_GRID2(j)->rgba[3];
            p++;
            p->w[0] = YI_GRID2(j)->xyz[0];
            p->w[1] = YI_GRID2(j)->xyz[1];
            p->w[2] = 0;
            p->w[3] = 0;
            p++;
            ss = ((float)i + 1.0f) * 0.125f;
            tt = fj * 0.1015625f;
            ss += func_002E89C0(a) * s->fC0E00 * alpha;
            tt += func_002E89C0(ph) * s->fC0E00 * alpha;
            ph += step;
            if (ph > 3.141592653589793) {
                ph -= 6.283185307179586;
            }
            ss += func_002E89C0(b) * s->fC0E00 / 3.0f * alpha;
            tt += func_002E89C0(ph2) * s->fC0E00 / 3.0f * alpha;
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
            ((YiStq *)p)->s = yi_f2u(ss);
            ((YiStq *)p)->t = yi_f2u(tt);
            ((YiStq *)p)->q = 0x3F800000;
            YI_GRID2(j)->st.s = ((YiStq *)p)->s;
            YI_GRID2(j)->st.t = ((YiStq *)p)->t;
            YI_GRID2(j)->st.q = ((YiStq *)p)->q;
            p++;
            if ((s->wC0DE0 & 1) && alpha < 1.0f) {
                p->w[0] = ((float)s->bC0E0C - 128.0f) * alpha + 128.0f;
                p->w[1] = ((float)s->bC0E0D - 128.0f) * alpha + 128.0f;
                p->w[2] = ((float)s->bC0E0E - 128.0f) * alpha + 128.0f;
                p->w[3] = alpha * 128.0f;
            } else {
                p->w[0] = s->bC0E0C;
                p->w[1] = s->bC0E0D;
                p->w[2] = s->bC0E0E;
                p->w[3] = 0x80;
            }
            YI_GRID2(j)->rgba[0] = p->w[0];
            YI_GRID2(j)->rgba[1] = p->w[1];
            YI_GRID2(j)->rgba[2] = p->w[2];
            YI_GRID2(j)->rgba[3] = p->w[3];
            p++;
            p->w[0] = xi * 16;
            p->w[1] = yj * 16;
            p->w[2] = 0;
            p->w[3] = 0;
            YI_GRID2(j)->xyz[0] = p->w[0];
            YI_GRID2(j)->xyz[1] = p->w[1];
            YI_GRID2(j)->xyz[2] = p->w[2];
            YI_GRID2(j)->xyz[3] = p->w[3];
            p++;
        }
        i++;
        tag->w[0] |= ((p - tag) - 1) / 3;
    } while (i < 8);

    tag = p;
    yi_gs_tag(tag, 0x8000, 0x10000000, 0xE);
    p++;
    yi_gs_ad(p++, 0x0A080000 | (zbp / 2048), 0x4C);
    yi_gs_ad(p++, 0, 0x3F);
    yi_gs_ad(p++, (u64)((s->w9F1F8 >> 11) | 0x31000000), 0x4E);
    yi_gs_ad(p++, 0x20000, 0x47);
    yi_gs_ad(p++, 1, 0x45);
    yi_gs_ad(p++, -4, 0x44);
    yiHighestBit16(0x200);
    yiHighestBit16(0x1A0);
    yi_gs_ad(p++, 0x6800080000ALL, 8);
    yi_gs_ad(p++, YI_TEX0(fbp / 64), 6);
    yi_gs_ad(p++, 0x200, 0x14);
    yi_gs_ad(p++, 0x8000000080LL, 0x3B);
    yi_gs_ad(p++, 0x116, 0);
    yi_gs_ad(p++, 0x3F80000080808080LL, 1);
    yi_gs_ad(p++, 0, 3);
    yi_gs_ad(p++, 0x173007000LL, 0xD);
    yi_gs_ad(p++, 0x1A002000, 3);
    yi_gs_ad(p++, 0x18D009000LL, 5);
    yi_gs_ad(p++, 0, 0x3F);
    tag->w[0] |= (p - tag) - 1;

    yi_gs_tag(p, 0x8000, 0x10000000, 0xE);
    tag = p++;
    yi_gs_ad(p++, 0x01080000 | (fbp / 2048), 0x4C);
    yi_gs_ad(p++, (u64)((s->w9F1F8 >> 11) | 0x31000000), 0x4E);
    yi_gs_ad(p++, 0, 0x45);
    yi_gs_ad(p++, 0x20000, 0x47);
    yi_gs_ad(p++, 0xFFC00FFC00ALL, 8);
    tag->w[0] |= (p - tag) - 1;
    yiScreff_SendPacket((int)pkt, p - pkt);
    func_002DA610(0, 0);
    s->fC0DE8 += s->fC0DF8 * 1.5;
    s->wC0E10++;
    s->fC0DEC += s->fC0DF8;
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
    p1[2] = 0x4C;
    p1[3] = 0;

    p2 = &pkt[8];
    p2[0] = 0x20000;
    p2[1] = 0;
    p2[2] = 0x47;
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
    p7[2] = 0x3F;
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

void yiScreff_CaptureFrameAfterDelay(Sys597F00 *s)
{
    s32 dbuf;
    u32 fbp;
    YiGifQword *pkt;
    YiGifQword *p;
    int n;

    if (s->wC0E10 != 10) {
        s->wC0E10++;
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
    yi_gif_ad(p++, 0x020800D0, 0x4C);
    {
        YiGifQword *q = p++;
        q->w[0] = 0;
        q->w[1] = 0;
        *(void **)&q->w[2] = (void *)0x3F;
        q->w[3] = 0;
    }
    yi_gif_ad(p++, (u64)((s->w9F1F8 >> 11) | 0x01000000) | ((u64)1 << 32), 0x4E);
    yi_gif_ad(p++, 0, 0x45);
    yi_gif_ad(p++, 0x20000, 0x47);
    {
        int c1 = 1;
        yiHighestBit16(0x200);
        yiHighestBit16(0x1A0);
        yi_gif_ad(p++, 0x68000800005LL, 8);
        yi_gif_ad(p++, 0x8000000080LL, 0x3B);
        yi_gif_ad(p++, YI_TEX0(fbp / 64), 6);
        yi_gif_ad(p++, 0x261, 0x14);
        yi_gif_ad(p++, 0x16, 0);
        yi_gif_ad(p++, 0x3F80000080808080LL, c1);
    }
    yi_gif_ad(p++, 0, 2);
    yi_gif_ad(p++, 0x73007000, 0xD);
    yi_gif_ad(p++, 0x3F5000003F800000LL, 2);
    yi_gif_ad(p++, 0x8D009000, 5);
    yi_gif_ad(p++, 0, 0x3F);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket((int)pkt, n);

    pkt = p;
    yi_gif_tag(pkt, 0x8000, 0x10000000, 0xE);
    p++;
    yi_gif_ad(p++, (s32)(0x01080000 | (fbp / 2048)), 0x4C);
    yi_gif_ad(p++, 0, 0x45);
    yi_gif_ad(p++, (u64)((s->w9F1F8 >> 11) | 0x31000000), 0x4E);
    yi_gif_ad(p++, 0x20000, 0x47);
    n = p - pkt;
    pkt->w[0] |= n - 1;
    yiScreff_SendPacket((int)pkt, n);

    func_002DA610(0, 0);
    s->wC0E10++;
}
