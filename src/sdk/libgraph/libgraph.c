/* tu_347 0x2d98a8-0x2dba00: low; libgraph; split at 0x2d98a8: library split: 0x2D9730-0x2D98A8 is FFX platform glue (FFXIsPC, FFXGetLang, FFXSetVideoMode: Switch-port names), 0x2D98A8 is sceGsResetGraph (libgraph); tu_map's low boundary 0x2D9730 put both in one TU (config/tu_map.tsv) */
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#include "ffx/platform_libc_ext.h"

unsigned long GsPutIMR(unsigned long mask);
int DisableIntc(int irq);
void RemoveIntcHandler(int irq, int id);
void SetGsCrt(int interlace, int omode, int ffmode);

void sceGsResetGraph(int mode, int interlace, int omode, int ffmode)
{
    GsVideoMode *gp;

    mode = (s16)mode;
    interlace = (s16)interlace;
    omode = (s16)omode;
    ffmode = (s16)ffmode;
    switch (mode) {
    case 0:
        gp = &sceGsGetGParam()->fields;
        *(volatile unsigned long *)0x12001000 = 0x200; /* volatile: GS CSR (HW MMIO) */
        gp->interlace = interlace;
        gp->omode = omode;
        gp->version = (s16)((*(volatile unsigned long *)0x12001000 >> 16) & 0xFF); /* volatile: GS CSR (HW MMIO) */
        GsPutIMR(0xFF00);
        gp->ffmode = (ffmode != 0);
        if (gp->vimode != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->vblank_id);
            gp->vimode = 0;
            gp->vblank_id = 0;
        }
        SetGsCrt(interlace & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *(volatile unsigned long *)0x12001000 = 0x100; /* volatile: GS CSR (HW MMIO) */
        break;
#ifndef FFX_TARGET_JP
    case 5:
        gp = &sceGsGetGParam()->fields;
        gp->ffmode = (ffmode != 0);
        gp->interlace = interlace;
        gp->omode = omode;
        gp->version = (s16)((*(volatile unsigned long *)0x12001000 >> 16) & 0xFF); /* volatile: GS CSR (HW MMIO) */
        SetGsCrt(interlace & 1, omode & 0xFF, ffmode & 1);
        break;
#endif
    }
}

GsGParam *sceGsGetGParam(void)
{
    return &g_SceGsGParam;
}

extern u_long128 _lg_g_SceGsResetPathVif1Packet[2] __asm__("g_SceGsResetPathVif1Packet");

void sceGsResetPath(void)
{
    register u32 a0 __asm__("$4") = 0;

    *(volatile u32 *)0x10003C10 = 1; /* volatile: VIF1_FBRST (HW MMIO) */
    *(volatile u32 *)0x10003C20 = 2; /* volatile: VIF1_ERR (HW MMIO) */
    SYNC();
    __asm__ volatile("cfc2.ni %0, $vi28" : "+r"(a0));
    a0 |= 0x200;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(a0));
    SYNC_P();
    *(volatile u_long128 *)0x10005000 = _lg_g_SceGsResetPathVif1Packet[0]; /* volatile: VIF1_FIFO (HW MMIO) */
    *(volatile u_long128 *)0x10005000 = _lg_g_SceGsResetPathVif1Packet[1]; /* volatile: VIF1_FIFO (HW MMIO) */
    *(volatile u32 *)0x10003000 = 1; /* volatile: GIF_CTRL (HW MMIO) */
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * sceGsSetDefDispEnv (sceGsSetDefDispEnv) and the view type GsDispEnvWords declared
 * with it are adapted from the ICO decompilation's sce/libgraph/graph003.c and
 * sce/libgraph/libgraph.h: renamed to this project's names, using this unit's
 * GsGParam view and data declarations, and with the two interlaced dy terms
 * written as plain statements instead of statement expressions.
 * The notice applies to these parts; it does not relicense the rest of this
 * file or the repository.
 *
 * Source: https://github.com/nathanialf/ico.git, commit 5ebb9a4bd285ff63dac17ad5689a41c1a8663442,
 * LICENSE sha256 5863dd400e983ed3da8f00cca4ed44da13df942968a806a6d7834d2f7ca3547a
 *
 * MIT License
 *
 * Copyright (c) 2026 the ico decompilation contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/* DEBT(TYPE): the 64-bit values go through a typedef of long long, as in the source. With plain long long,
 * or with s64 (a typedef of long), this compiler groups the OR chains differently and the arms grow by four or
 * eight instructions. */
typedef long long GsLong;

/* PMODE, SMODE2, DISPFB, DISPLAY and BGCOLOR, one 64-bit word each: GsDispEnv below, with DISPFB as a plain word. */
typedef struct GsDispEnvWords {
    GsLong pmode;
    GsLong smode2;
    GsLong dispfb;
    GsLong display;
    GsLong bgcolor;
} GsDispEnvWords;

extern char g_SceGsDefDispEnvModeErrFmt[]; /* "sceGsDefDispEnv:Not support displaymode for %d!!\n" */

void sceGsSetDefDispEnv(SgDispEnv *env, s16 psm, s16 w, s16 h, s16 dx, s16 dy)
{
    GsVideoMode *gp = &sceGsGetGParam()->fields;

    GsDispEnvWords *disp = (GsDispEnvWords *)env;
    disp->pmode = 0x66;
    if (gp->interlace != 0) {
        if (gp->ffmode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((GsLong)(psm & 0xF) << 15) | ((GsLong)(((w + 0x3F) >> 6) & 0x3F) << 9);

    if (gp->omode == 2) {
        if (gp->interlace == 1) {
            int e;
            GsLong ddy;
            int q;
            GsLong magh;
            GsLong ddx;
            GsLong dw;
            GsLong display;

            e = dy + 0x32;
            /* DEBT(ORDER): the empty asm stands in for unknown original text (presumably a plain
             * `(dy + 0x32) & 0xFFF`). It places this arm's divide-by-zero trap ahead of the shift, as in the
             * original; without it six words differ. */
            __asm__("" : "+r"(e));
            ddy = (GsLong)(e & 0xFFF) << 12;
            q = (w + 0x9FF) / w;
            magh = (GsLong)(q - 1) << 23;
            ddx = ((GsLong)(dx * q) + 0x27C) & 0xFFF;
            dw = (GsLong)(q * w - 1) << 32;

            if (gp->ffmode) {
                display = magh | dw | (ddx | (GsLong)(h * 2 - 1) << 44) | ddy;
            } else {
                display = magh | dw | (ddx | (GsLong)(h - 1) << 44) | ddy;
            }
            disp->display = display;
        } else {
            int q = (w + 0x9FF) / w;
            GsLong dh = (GsLong)(h - 1) << 44;

            disp->display = (GsLong)(q - 1) << 23 | (GsLong)(q * w - 1) << 32 |
                            ((((GsLong)(dx * q) + 0x27C) & 0xFFF) | dh) |
                            (GsLong)((dy + 0x19) & 0xFFF) << 12;
        }
    } else if (gp->omode == 3) {
        if (gp->interlace == 1) {
            int e;
            GsLong ddy;
            int q;
            GsLong magh;
            GsLong ddx;
            GsLong dw;
            GsLong display;

            e = dy + 0x48;
            /* DEBT(ORDER): as in the omode 2 arm (presumably a plain `(dy + 0x48) & 0xFFF`). */
            __asm__("" : "+r"(e));
            ddy = (GsLong)(e & 0xFFF) << 12;
            q = (w + 0x9FF) / w;
            magh = (GsLong)(q - 1) << 23;
            ddx = ((GsLong)(dx * q) + 0x290) & 0xFFF;
            dw = (GsLong)(q * w - 1) << 32;

            if (gp->ffmode) {
                display = magh | dw | (ddx | (GsLong)(h * 2 - 1) << 44) | ddy;
            } else {
                display = magh | dw | (ddx | (GsLong)(h - 1) << 44) | ddy;
            }
            disp->display = display;
        } else {
            int q = (w + 0x9FF) / w;
            GsLong dh = (GsLong)(h - 1) << 44;

            disp->display = (GsLong)(q - 1) << 23 | (GsLong)(q * w - 1) << 32 |
                            ((((GsLong)(dx * q) + 0x290) & 0xFFF) | dh) |
                            (GsLong)((dy + 0x24) & 0xFFF) << 12;
        }
    } else {
        printf(g_SceGsDefDispEnvModeErrFmt, gp->omode);
    }
    disp->bgcolor = 0;
}

void sceGsPutDispEnv(SgDispEnv *env) {
    if (sceGsGetGParam()->fields.version == 1) {
        *(volatile unsigned long *)0x12000000 = env->pmode; /* volatile: GS PMODE (HW MMIO) */
        *(volatile unsigned long *)0x12000070 = env->dispfb.value; /* volatile: GS DISPFB1 (HW MMIO) */
        *(volatile unsigned long *)0x12000080 = env->display; /* volatile: GS DISPLAY1 (HW MMIO) */
        *(volatile unsigned long *)0x120000C0 = env->bgcolor; /* volatile: GS EXTDATA (HW MMIO) */
    } else {
        *(volatile unsigned long *)0x12000000 = env->pmode; /* volatile: GS PMODE (HW MMIO) */
        *(volatile unsigned long *)0x12000020 = env->smode2.value; /* volatile: GS SMODE2 (HW MMIO) */
        *(volatile unsigned long *)0x12000090 = env->dispfb.value; /* volatile: GS DISPFB2 (HW MMIO) */
        *(volatile unsigned long *)0x120000A0 = env->display; /* volatile: GS DISPLAY2 (HW MMIO) */
        *(volatile unsigned long *)0x120000E0 = env->bgcolor; /* volatile: GS BGCOLOR (HW MMIO) */
    }
}

s16 sceGszbufaddr(s16 format, s16 width, s16 height) {
    GsGParam *state = sceGsGetGParam();
    int columns = (width + 63) / 64;
    int rows;
    if (format & 2) rows = (height + 63) / 64;
    else rows = (height + 31) / 32;
    if ((state->packed[0] & 0x0000ffff0000ffffUL) == 1) return columns * rows;
    return columns * rows * 2;
}

int sceGsSetDefDrawEnv(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm)
{
    p->ad.frame.reg = 0x4C;
    p->ad.frame.data = ((unsigned long)(((w + 63) >> 6) & 0x3F) << 16) | ((unsigned long)(psm & 0xF) << 24);
    p->ad.zbuf.reg = 0x4E;
    if (ztest == 0) {
        p->ad.zbuf.data = sceGszbufaddr(psm, w, h) | ((unsigned long)(zpsm & 0xF) << 24) | (1UL << 32);
    } else {
        p->ad.zbuf.data = sceGszbufaddr(psm, w, h) | ((unsigned long)(zpsm & 0xF) << 24);
    }
    p->ad.xyoffset.reg = 0x18;
    p->ad.xyoffset.data = ((0x800UL - (s16)(w >> 1)) << 4) | ((0x800UL - (s16)(h >> 1)) << 36);
    p->ad.scissor.reg = 0x40;
    p->ad.scissor.data = ((unsigned long)(w - 1) << 16) | ((unsigned long)(s16)(h - 1) << 48);
    p->ad.prmodecont.reg = 0x1A;
    p->ad.prmodecont.data |= 1;
    p->ad.colclamp.reg = 0x46;
    p->ad.colclamp.data |= 1;
    p->ad.dthe.reg = 0x45;
    if (psm & 2) {
        p->ad.dthe.data |= 1;
    } else {
        p->ad.dthe.data &= ~1UL;
    }
    p->ad.test.reg = 0x47;
    if (ztest != 0) {
        p->ad.test.data = ((unsigned long)(ztest & 3) << 17) | 0x10000;
    } else {
        p->ad.test.data = 0x30000;
    }
    SYNC();
    return 8;
}

int sceGsSetDefClear(unsigned long *p, s16 test, s16 x, s16 y, s16 width, s16 height, u8 r, u8 g, u8 b, u8 a, u32 z) {
    unsigned long color = r | ((unsigned long)g << 8) | ((unsigned long)b << 16) | ((unsigned long)a << 24) | 0x3f80000000000000UL;
    unsigned long start = (x * 16) | ((unsigned long)(y * 16) << 16) | ((unsigned long)z << 32);
    unsigned long end = ((x + width) * 16) | ((unsigned long)((y + height) * 16) << 16) | ((unsigned long)z << 32);
    p[1]=0x47;
    p[0]=0x30000;
    p[2]=6;
    p[3]=0;
    p[5]=1;
    p[4]=color;
    p[6]=start;
    p[7]=5;
    p[9]=5;
    p[8]=end;
    p[11]=0x47;
    if (test) {
        p[10] = ((unsigned long)(test & 3) << 17) | 0x10000;
    } else {
        p[10] = 0x30000;
    }
    /* Publish the completed packet before the DMA consumer reads it. */
    SYNC();
    return 6;
}

extern char g_SceGsPutDrawEnvDmaTimeoutMsg[];

int sceGsPutDrawEnv(void *packet)
{
    unsigned int timeout = 0;

    while (GIF_CHCR & 0x100) {
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsPutDrawEnvDmaTimeoutMsg);
            return -1;
        }
    }
    DMA_GIF_QWC = (int)(*(unsigned long *)packet & 0x7fff) + 1;
    if (((unsigned int)packet & 0x70000000) == 0x70000000) {
        DMA_GIF_MADR = ((unsigned int)packet & 0xfffffff) | 0x80000000;
    } else {
        DMA_GIF_MADR = (unsigned int)packet & 0xfffffff;
    }
    GIF_CHCR = 0x101;
    return 0;
}

void sceGsSetDefDBuff(SgDBuff *db, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear)
{
    GsGParam *gp = sceGsGetGParam();
    s16 fbp;

    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->page[0].draw, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->page[1].draw, psm, w, h, ztest, zpsm);
    if (clear) {
        s16 x = 0x800 - (w >> 1);
        s16 y = 0x800 - (h >> 1);
        sceGsSetDefClear(db->page[0].clear, ztest, x, y, w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(db->page[1].clear, ztest, x, y, w, h, 0, 0, 0, 0, 0);
    }
    *(u_long128 *)&db->page[0].tag = 0;
    *(u_long128 *)&db->page[1].tag = 0;
    db->page[0].tag.NLOOP = clear ? 14 : 8;
    db->page[0].tag.EOP = 1;
    db->page[0].tag.NREG = 1;
    db->page[0].tag.REGS0 = 0xE;
    db->page[1].tag.NLOOP = clear ? 14 : 8;
    db->page[1].tag.EOP = 1;
    db->page[1].tag.NREG = 1;
    db->page[1].tag.REGS0 = 0xE;
    fbp = sceGszbufaddr(psm, w, h);
    if ((gp->packed[0] & 0x0000ffff0000ffffUL) == 0x0000000100000001UL || gp->fields.interlace == 0) {
        s16 half = fbp >> 1;
        db->disp[1].dispfb.bits.FBP = half;
        db->page[0].draw.bits.frame.FBP = fbp >> 1;
    }
}

/* Module: sound/vu glue */

int sceGsSwapDBuff(SgDBuff *base, int side)
{
    int ret;

    side &= 1;
    sceGsPutDispEnv(&base->disp[side]);
    if (side != 0) {
        ret = sceGsPutDrawEnv(&base->page[1].tag);
    } else {
        ret = sceGsPutDrawEnv(&base->page[0].tag);
    }
    return ret;
}

void VSync(void);
long VSync2(void);

int sceGsSyncV(int mode)
{
    GsGParam *state = sceGsGetGParam();

    if (state->fields.vimode == 0) {
        VSync();
        if (state->fields.interlace == 1) {
            return (int)((*(volatile unsigned long *)0x12001000 >> 13) & 1); /* volatile: GS CSR (HW MMIO) */
        }
    } else {
        long bit = (VSync2() >> 13) & 1;
        if (state->fields.interlace == 1) {
            return (int)bit;
        }
    }
    return 1;
}

extern char g_SceGsSyncPathDma1TimeoutMsg[]; /* timeout messages and register dump formats */
extern char g_SceGsSyncPathDma2TimeoutMsg[];
extern char g_SceGsSyncPathVif1TimeoutMsg[];
extern char g_SceGsSyncPathVu1TimeoutMsg[];
extern char g_SceGsSyncPathGifTimeoutMsg[];
extern char g_SceGsSyncPathD1ChcrFmt[];
extern char g_SceGsSyncPathD1TadrFmt[];
extern char g_SceGsSyncPathD1MadrFmt[];
extern char g_SceGsSyncPathD1QwcFmt[];
extern char g_SceGsSyncPathD2ChcrFmt[];
extern char g_SceGsSyncPathD2TadrFmt[];
extern char g_SceGsSyncPathD2MadrFmt[];
extern char g_SceGsSyncPathD2QwcFmt[];
extern char g_SceGsSyncPathVif1StatFmt[];
extern char g_SceGsSyncPathGifStatFmt[];

#define GS_REG(a) (*(volatile u32 *)(a)) /* volatile: GS privileged HW MMIO register */

/* Report a PATH1/2/3 transfer that does not finish, with the DMA, VIF1 and GIF registers. */
static inline int gs_sync_path_timeout(char *msg)
{
    printf(msg);
    printf(g_SceGsSyncPathD1ChcrFmt, GS_REG(0x10009000));
    printf(g_SceGsSyncPathD1TadrFmt, GS_REG(0x10009030));
    printf(g_SceGsSyncPathD1MadrFmt, GS_REG(0x10009010));
    printf(g_SceGsSyncPathD1QwcFmt, GS_REG(0x10009020));
    printf(g_SceGsSyncPathD2ChcrFmt, GS_REG(0x1000A000));
    printf(g_SceGsSyncPathD2TadrFmt, GS_REG(0x1000A030));
    printf(g_SceGsSyncPathD2MadrFmt, GS_REG(0x1000A010));
    printf(g_SceGsSyncPathD2QwcFmt, GS_REG(0x1000A020));
    printf(g_SceGsSyncPathVif1StatFmt, GS_REG(0x10003C00));
    printf(g_SceGsSyncPathGifStatFmt, GS_REG(0x10003020));
    return -1;
}

/* sceGsSyncPath: wait for (mode 0) or report (mode != 0) the PATH1/2/3 transfers */
int sceGsSyncPath(int mode, int timeout)
{
    u32 cnt = 0;
    u32 st;
    int ret;

    if (mode == 0) {
        while (GS_REG(0x10009000) & 0x100) {
            if (cnt++ > 0x1000000) {
                return gs_sync_path_timeout(g_SceGsSyncPathDma1TimeoutMsg);
            }
        }
        while (GS_REG(0x1000A000) & 0x100) {
            if (cnt++ > 0x1000000) {
                return gs_sync_path_timeout(g_SceGsSyncPathDma2TimeoutMsg);
            }
        }
        while (GS_REG(0x10003C00) & 0x1F000003) {
            if (cnt++ > 0x1000000) {
                return gs_sync_path_timeout(g_SceGsSyncPathVif1TimeoutMsg);
            }
        }
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(st));
        while (st & 0x100) {
            if (cnt++ > 0x1000000) {
                return gs_sync_path_timeout(g_SceGsSyncPathVu1TimeoutMsg);
            }
            __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(st));
        }
        while (GS_REG(0x10003020) & 0xC00) {
            if (cnt++ > 0x1000000) {
                return gs_sync_path_timeout(g_SceGsSyncPathGifTimeoutMsg);
            }
        }
        return 0;
    }
    ret = 0;
    if (GS_REG(0x10009000) & 0x100) {
        ret |= 1;
    }
    if (GS_REG(0x1000A000) & 0x100) {
        ret |= 2;
    }
    if (GS_REG(0x10003C00) & 0x1F000003) {
        ret |= 4;
    }
    __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(st));
    if (st & 0x100) {
        ret |= 8;
    }
    if (GS_REG(0x10003020) & 0xC00) {
        ret |= 0x10;
    }
    return ret;
}
extern char g_SceGsSetDefLoadImageTooBigMsg[];


int sceGsSetDefLoadImage(void *image, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h)
{
    GsLoadImage *p = image;
    int qwc = 0;

    switch (dpsm) {
    case 0x00:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 0x01:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    default:
        break;
    }
    if (qwc > 0x7FFF) {
        printf(g_SceGsSetDefLoadImageTooBigMsg);
        return 0;
    }
    *(u_long128 *)&p->giftag1 = 0;
    p->giftag1.NLOOP = 4;
    p->giftag1.NREG = 1;
    p->giftag1.REGS0 = 0xE;
    p->bitbltbuf = ((unsigned long)dbp << 32) | ((unsigned long)dbw << 48) | ((unsigned long)dpsm << 56);
    p->bitbltbufaddr = 0x50;
    p->trxpos = ((unsigned long)x << 32) | ((unsigned long)y << 48);
    p->trxposaddr = 0x51;
    p->trxreg = ((unsigned long)w) | ((unsigned long)h << 32);
    p->trxregaddr = 0x52;
    p->trxdir = 0;
    p->trxdiraddr = 0x53;
    *(u_long128 *)&p->giftag2 = 0;
    p->giftag2.NLOOP = qwc;
    p->giftag2.EOP = 1;
    p->giftag2.FLG = 2;
    SYNC();
    return 6;
}


int sceGsSetDefStoreImage(GsStoreImage *p, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h)
{
    *(u_long128 *)&p->gif.giftag = 0;
    p->vifcode[0] = 0;
    p->vifcode[1] = 0x06008000;
    p->vifcode[2] = 0x13000000;
    p->vifcode[3] = 0x50000006;
    p->gif.giftag.NLOOP = 5;
    p->gif.giftag.EOP = 1;
    p->gif.giftag.NREG = 1;
    p->gif.giftag.REGS0 = 0xE;
    p->gif.bitbltbuf.value = ((unsigned long)sbp) | ((unsigned long)sbw << 16) | ((unsigned long)spsm << 24);
    p->gif.bitbltbufaddr = 0x50;
    p->gif.trxpos = ((unsigned long)x) | ((unsigned long)y << 16);
    p->gif.trxposaddr = 0x51;
    p->gif.trxreg.value = ((unsigned long)w) | ((unsigned long)h << 32);
    p->gif.trxregaddr = 0x52;
    p->gif.finish = 0;
    p->gif.finishaddr = 0x61;
    p->gif.trxdir = 1;
    p->gif.trxdiraddr = 0x53;
    SYNC();
    return 7;
}

extern char g_SceGsExecLoadImageDmaTimeoutMsg[];

int sceGsExecLoadImage(void *packet, void *src)
{
    unsigned int timeout = 0;

    while (*(volatile unsigned int *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsExecLoadImageDmaTimeoutMsg);
            return -1;
        }
    }
    *(volatile unsigned int *)0x1000A020 = 6; /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
    if (((unsigned int)packet & 0x70000000) == 0x70000000) {
        *(volatile unsigned int *)0x1000A010 = ((unsigned int)packet & 0xfffffff) | 0x80000000; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
    } else {
        *(volatile unsigned int *)0x1000A010 = (unsigned int)packet & 0xfffffff; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
    }
    *(volatile unsigned int *)0x1000A000 = 0x101; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
    while (*(volatile unsigned int *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsExecLoadImageDmaTimeoutMsg);
            return -1;
        }
    }
    *(volatile unsigned int *)0x1000A020 = (int)(*((unsigned long *)packet + 10) & 0x7fff); /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
    if (((unsigned int)src & 0x70000000) == 0x70000000) {
        *(volatile unsigned int *)0x1000A010 = ((unsigned int)src & 0xfffffff) | 0x80000000; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
    } else {
        *(volatile unsigned int *)0x1000A010 = (unsigned int)src & 0xfffffff; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
    }
    *(volatile unsigned int *)0x1000A000 = 0x101; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
    return 0;
}

extern char g_SceGsStoreImageDma1ErrMsg[];
extern char g_SceGsExecStoreImageGsTimeoutMsg[];
extern char g_SceGsStoreImageDma1FromGsErrMsg[];
extern char g_SceGsStoreImageVif1DataErrMsg[];
extern u_long128 g_SceGsStoreImagePath3Unmask;
unsigned long GsGetIMR(void);
unsigned long _libgraph_GsPutIMR(unsigned long mask) __asm__("GsPutIMR");

int sceGsExecStoreImage(GsStoreImage *sp, void *destination)
{
    register s32 r2_3_1 __asm__("$3");
    int r_2_1;
    u_long128 *dstaddr = destination;
    union {
        u_long128 q;
        u8 b[16];
    } tmp;
    unsigned int timeout = 0;
    int dma_qwc = 0;
    int rem_qwc = 0;
    int rem_bytes = 0;
    int pad_qwc = 0;
    int i;
    int h_aligned = 0;
    int w = (int)(sp->gif.trxreg.value & 0xFFF);
    int psm = (int)((sp->gif.bitbltbuf.value >> 24) & 0x3F);
    int h = (int)((sp->gif.trxreg.value >> 32) & 0xFFF);
    int bytes;
    unsigned long old_imr;

    switch (psm) {
    case 0x00:
    case 0x30:
        bytes = w * h * 4;
        rem_bytes = bytes & 0xF;
        dma_qwc = (bytes >> 4) & 0xFFFFFFF8UL;
        rem_qwc = (bytes >> 4) & 7;
        if (rem_bytes == 0) {
            h_aligned = h;
            pad_qwc = 0;
        } else {
            int hv = h + 3;
            h_aligned = hv & 0x1FFC;
            r2_3_1 = w * h_aligned;
            r_2_1 = r2_3_1 >> 2;
            pad_qwc = r_2_1 - dma_qwc - rem_qwc - 1;
        }
        break;
    case 0x01:
    case 0x31:
        bytes = w * h * 3;
        rem_bytes = bytes & 0xF;
        dma_qwc = (bytes >> 4) & 0xFFFFFFF8UL;
        rem_qwc = (bytes >> 4) & 7;
        if (rem_bytes == 0) {
            h_aligned = h;
            pad_qwc = 0;
        } else {
            int m;
            h_aligned = (h + 15) & 0x1FF0;
            m = w * h_aligned;
            r_2_1 = (m * 3) >> 4;
            r2_3_1 = r_2_1 - dma_qwc;
            pad_qwc = r2_3_1 - rem_qwc - 1;
        }
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        bytes = w * h * 2;
        rem_bytes = bytes & 0xF;
        rem_qwc = (bytes >> 4) & 7;
        dma_qwc = (bytes >> 4) & 0xFFFFFFF8UL;
        if (rem_bytes == 0) {
            h_aligned = h;
            pad_qwc = 0;
        } else {
            int hv = h + 7;
            h_aligned = hv & 0xFFFFFFF8UL;
            r2_3_1 = w * h_aligned;
            r_2_1 = r2_3_1 >> 3;
            pad_qwc = r_2_1 - dma_qwc - rem_qwc - 1;
        }
        break;
    case 0x13:
    case 0x1B:
        bytes = w * h;
        rem_bytes = bytes & 0xF;
        rem_qwc = (bytes >> 4) & 7;
        dma_qwc = (bytes >> 4) & 0xFFFFFFF8UL;
        if (rem_bytes == 0) {
            h_aligned = h;
            pad_qwc = 0;
        } else {
            int hv = h + 7;
            h_aligned = hv & 0xFFFFFFF8UL;
            r2_3_1 = w * h_aligned;
            r_2_1 = r2_3_1 >> 4;
            pad_qwc = r_2_1 - dma_qwc - rem_qwc - 1;
        }
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        {
            int pix = w * h;
            bytes = pix >> 1;
            rem_bytes = bytes & 0xF;
            rem_qwc = (pix >> 5) & 7;
            dma_qwc = (pix >> 5) & 0xFFFFFFF8UL;
            if (rem_bytes == 0) {
                h_aligned = h;
                pad_qwc = 0;
            } else {
                int hv = h + 7;
                h_aligned = hv & 0xFFFFFFF8UL;
                r2_3_1 = w * h_aligned;
                r_2_1 = r2_3_1 >> 5;
                pad_qwc = r_2_1 - dma_qwc - rem_qwc - 1;
            }
        }
        break;
    default:
        break;
    }


    if (0 != rem_bytes) {
        *(volatile unsigned long *)(((u32)&sp->gif.trxreg.value) | 0x20000000) = /* volatile: uncached EE memory alias (0x20000000) */
            (unsigned long)(int)(sp->gif.trxreg.value & 0xFFF) | ((unsigned long)h_aligned << 32);
    }

    while (*(volatile u32 *)0x10009000 & 0x100) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsStoreImageDma1ErrMsg);
            return -1;
        }
    }

    old_imr = _libgraph_GsPutIMR(GsGetIMR() | 0x200);
    *(volatile unsigned long *)0x12001000 = 2; /* volatile: GS CSR (HW MMIO) */
    *(volatile u32 *)0x10009020 = 7; /* volatile: DMA D1_QWC (VIF1) (HW MMIO) */
    if (((u32)sp & 0x70000000) == 0x70000000) {
        *(volatile u32 *)0x10009010 = ((u32)sp & 0x0FFFFFFF) | 0x80000000; /* volatile: DMA D1_MADR (VIF1) (HW MMIO) */
    } else {
        *(volatile u32 *)0x10009010 = (u32)sp & 0x0FFFFFFF; /* volatile: DMA D1_MADR (VIF1) (HW MMIO) */
    }
    *(volatile u32 *)0x10009000 = 0x101; /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */

    while (*(volatile u32 *)0x10009000 & 0x100) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsStoreImageDma1ErrMsg);
            return -1;
        }
    }

    while ((*(volatile unsigned long *)0x12001000 & 2) == 0) { /* volatile: GS CSR (HW MMIO) */
        if (timeout++ > 0x1000000U) {
            printf(g_SceGsExecStoreImageGsTimeoutMsg);
            *(volatile u_long128 *)0x10005000 = g_SceGsStoreImagePath3Unmask; /* volatile: VIF1_FIFO (HW MMIO) */
            return -1;
        }
    }

    *(volatile u32 *)0x10003C00 = 0x800000; /* volatile: VIF1_STAT (HW MMIO) */
    *(volatile unsigned long *)0x12001040 = 1; /* volatile: GS BUSDIR (HW MMIO) */

    if (dma_qwc != 0) {
        *(volatile u32 *)0x10009020 = dma_qwc; /* volatile: DMA D1_QWC (VIF1) (HW MMIO) */
        if (((u32)dstaddr & 0x70000000) == 0x70000000) {
            *(volatile u32 *)0x10009010 = ((u32)dstaddr & 0x0FFFFFFF) | 0x80000000; /* volatile: DMA D1_MADR (VIF1) (HW MMIO) */
        } else {
            *(volatile u32 *)0x10009010 = (u32)dstaddr & 0x0FFFFFFF; /* volatile: DMA D1_MADR (VIF1) (HW MMIO) */
        }
        *(volatile u32 *)0x10009000 = 0x100; /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
        while (*(volatile u32 *)0x10009000 & 0x100) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
            if (timeout++ > 0x1000000U) {
                printf(g_SceGsStoreImageDma1FromGsErrMsg);
                *(volatile unsigned long *)0x12001000 = 0x100; /* volatile: GS CSR (HW MMIO) */
                *(volatile unsigned long *)0x12001040 = 0; /* volatile: GS BUSDIR (HW MMIO) */
                *(volatile u32 *)0x10003000 = 1; /* volatile: GIF_CTRL (HW MMIO) */
                *(volatile u32 *)0x10003C10 = 1; /* volatile: VIF1_FBRST (HW MMIO) */
                return -1;
            }
        }
    }

    h_aligned = 0;
    if (rem_qwc != 0) {
        do {
            while ((*(volatile u32 *)0x10003C00 & 0x1F000000) == 0) { /* volatile: VIF1_STAT (HW MMIO) */
                if (timeout++ > 0x1000000U) {
                    printf(g_SceGsStoreImageVif1DataErrMsg);
                    *(volatile unsigned long *)0x12001000 = 0x100; /* volatile: GS CSR (HW MMIO) */
                    *(volatile unsigned long *)0x12001040 = 0; /* volatile: GS BUSDIR (HW MMIO) */
                    *(volatile u32 *)0x10003000 = 1; /* volatile: GIF_CTRL (HW MMIO) */
                    *(volatile u32 *)0x10003C10 = 1; /* volatile: VIF1_FBRST (HW MMIO) */
                    return -1;
                }
            }
            dstaddr[dma_qwc + h_aligned] = *(volatile u_long128 *)0x10005000; /* volatile: VIF1_FIFO (HW MMIO) */
            h_aligned++;
        } while (h_aligned < rem_qwc);
    }

    if (rem_bytes != 0) {
        while ((*(volatile u32 *)0x10003C00 & 0x1F000000) == 0) { /* volatile: VIF1_STAT (HW MMIO) */
            if (timeout++ > 0x1000000U) {
                printf(g_SceGsStoreImageVif1DataErrMsg);
                *(volatile unsigned long *)0x12001000 = 0x100; /* volatile: GS CSR (HW MMIO) */
                *(volatile unsigned long *)0x12001040 = 0; /* volatile: GS BUSDIR (HW MMIO) */
                *(volatile u32 *)0x10003000 = 1; /* volatile: GIF_CTRL (HW MMIO) */
                *(volatile u32 *)0x10003C10 = 1; /* volatile: VIF1_FBRST (HW MMIO) */
                return -1;
            }
        }
        tmp.q = *(volatile u_long128 *)0x10005000; /* volatile: VIF1_FIFO (HW MMIO) */
        for (h_aligned = 0; h_aligned < rem_bytes; h_aligned++) {
            ((u8 *)&dstaddr[dma_qwc + rem_qwc])[h_aligned] = tmp.b[h_aligned];
        }
        for (h_aligned = 0; h_aligned < pad_qwc; h_aligned++) {
            while ((*(volatile u32 *)0x10003C00 & 0x1F000000) == 0) { /* volatile: VIF1_STAT (HW MMIO) */
                if (timeout++ > 0x1000000U) {
                    printf(g_SceGsStoreImageVif1DataErrMsg);
                    *(volatile unsigned long *)0x12001000 = 0x100; /* volatile: GS CSR (HW MMIO) */
                    *(volatile unsigned long *)0x12001040 = 0; /* volatile: GS BUSDIR (HW MMIO) */
                    *(volatile u32 *)0x10003000 = 1; /* volatile: GIF_CTRL (HW MMIO) */
                    *(volatile u32 *)0x10003C10 = 1; /* volatile: VIF1_FBRST (HW MMIO) */
                    return -1;
                }
            }
            tmp.q = *(volatile u_long128 *)0x10005000; /* volatile: VIF1_FIFO (HW MMIO) */
        }
    }

    *(volatile u32 *)0x10003C00 = 0; /* volatile: VIF1_STAT (HW MMIO) */
    *(volatile unsigned long *)0x12001040 = 0; /* volatile: GS BUSDIR (HW MMIO) */
    _libgraph_GsPutIMR(old_imr);
    {
        u_long128 flush = g_SceGsStoreImagePath3Unmask;
        *(volatile unsigned long *)0x12001000 = 2; /* volatile: GS CSR (HW MMIO) */
        *(volatile u_long128 *)0x10005000 = flush; /* volatile: VIF1_FIFO (HW MMIO) */
    }
    return 0;
}

int sceGsSetDefDrawEnv2(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm)
{
    p->ad.frame.reg = 0x4D;
    p->ad.frame.data = ((unsigned long)((w >> 6) & 0x3F) << 16) | ((unsigned long)(psm & 0xF) << 24);
    p->ad.zbuf.reg = 0x4F;
    if (ztest == 0) {
        p->ad.zbuf.data = sceGszbufaddr(psm, w, h) | ((unsigned long)(zpsm & 0xF) << 24) | (1UL << 32);
    } else {
        p->ad.zbuf.data = sceGszbufaddr(psm, w, h) | ((unsigned long)(zpsm & 0xF) << 24);
    }
    p->ad.xyoffset.reg = 0x19;
    p->ad.xyoffset.data = ((0x800UL - (s16)(w >> 1)) << 4) | ((0x800UL - (s16)(h >> 1)) << 36);
    p->ad.scissor.reg = 0x41;
    p->ad.scissor.data = ((unsigned long)(w - 1) << 16) | ((unsigned long)(s16)(h - 1) << 48);
    p->ad.prmodecont.reg = 0x1A;
    p->ad.prmodecont.data |= 1;
    p->ad.colclamp.reg = 0x46;
    p->ad.colclamp.data |= 1;
    p->ad.dthe.reg = 0x45;
    if (psm & 2) {
        p->ad.dthe.data |= 1;
    } else {
        p->ad.dthe.data &= ~1UL;
    }
    p->ad.test.reg = 0x48;
    if (ztest != 0) {
        p->ad.test.data = ((unsigned long)(ztest & 3) << 17) | 0x10000;
    } else {
        p->ad.test.data = 0x30000;
    }
    SYNC();
    return 8;
}

/* Module: sound/misc glue, VU0 helpers */

int sceGsSwapDBuffDc(SgDBuffDc *base, int side)
{
    int ret;

    side &= 1;
    sceGsPutDispEnv(&base->disp[side]);
    if (side != 0) {
        ret = sceGsPutDrawEnv(&base->page[1].tag);
    } else {
        ret = sceGsPutDrawEnv(&base->page[0].tag);
    }
    return ret;
}

void memclr(u8 *p, int n)
{
    while (n-- != 0) {
        *p++ = 0;
    }
}

DmaChannel *sceDmaGetChan(int id)
{
    if ((u32)id < 10) {
        return g_SceDmaChannelTable[id];
    }
    return 0;
}

int sceDmaReset(int mode)
{
    u32 env[5];
    int old = V7_D_CTRL & 1;
    int i;

    for (i = 0; i < 10; i++) {
        if (g_SceDmaChannelEnableTable[i] != 0) {
            DmaChannel *ch = g_SceDmaChannelTable[i];
            ch->sadr = 0;
            ch->chcr.word = 0;
            ch->tadr = 0;
            ch->madr = 0;
            ch->asr1 = 0;
            ch->asr0 = 0;
        }
    }
    V7_D_STAT = 0xFF1F;
    V7_D_STAT &= 0xFF1F0000;
    memclr((u8 *)env, sizeof(env));
    sceDmaPutEnv(env);
    if (mode == 1) {
        V7_D_CTRL |= 1;
    }
    return old;
}

int func_002DB7E0(int v)
{
    int old = g_SceDmaDebugLevel;

    g_SceDmaDebugLevel = v;
    return old;
}

typedef struct DmaEnv {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcycle;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbsiz;
} DmaEnv;

extern u8 g_SceDmaStsTable[];
extern u8 g_SceDmaStdTable[];
extern u8 g_SceDmaMfdTable[];

int sceDmaPutEnv(void *arg)
{
    DmaEnv *env = arg;
    u32 ctrl, pcr, sqwc, rbsiz, rbadr;

    ctrl = *(volatile u32 *)0x1000E000; /* volatile: DMA D_CTRL (HW MMIO) */
    pcr = *(volatile u32 *)0x1000E020; /* volatile: DMA D_PCR (HW MMIO) */
    sqwc = *(volatile u32 *)0x1000E030; /* volatile: DMA D_SQWC (HW MMIO) */
    rbadr = *(volatile u32 *)0x1000E050; /* volatile: DMA D_RBOR (HW MMIO) */
    rbsiz = *(volatile u32 *)0x1000E040; /* volatile: DMA D_RBSR (HW MMIO) */
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (g_SceDmaStsTable[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (g_SceDmaStdTable[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (g_SceDmaMfdTable[env->mfd] << 2);
    if (env->rcycle != 0) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbadr = (u32)env->rbadr;
    rbsiz = env->rbsiz;
    *(volatile u32 *)0x1000E000 = ctrl; /* volatile: DMA D_CTRL (HW MMIO) */
    *(volatile u32 *)0x1000E020 = pcr; /* volatile: DMA D_PCR (HW MMIO) */
    *(volatile u32 *)0x1000E030 = sqwc; /* volatile: DMA D_SQWC (HW MMIO) */
    *(volatile u32 *)0x1000E050 = rbadr; /* volatile: DMA D_RBOR (HW MMIO) */
    *(volatile u32 *)0x1000E040 = rbsiz; /* volatile: DMA D_RBSR (HW MMIO) */
    g_SceDmaEnv = *(R7Blk20 *)env;
    return 0;
}

R7Blk20 *sceDmaGetEnv(R7Blk20 *d)
{
    *d = g_SceDmaEnv;
    return d;
}

#ifndef FFX_PARTIAL_EE
/* sceGsGetGParam exposes the current video mode before the first reset. */
GsGParam g_SceGsGParam PAL_DATA("gs_params") = {
    .fields = { .interlace = 1, .omode = 2, .ffmode = 1, .version = 3 }
};

/* sceGsResetPath streams the two command quadwords to the VIF1 FIFO.
 * StoreImage also sends a single MSKPATH3 command on completion. */
u_long128 _lg_g_SceGsResetPathVif1Packet[2] PAL_DATA("gs_reset_path") = {
    U128(0500000000000000, 2000000001000404),
    U128(0400000002000000, 0300000006000000)
};
u_long128 g_SceGsStoreImagePath3Unmask PAL_DATA("gs_unmask") =
    U128(0000000000000000, 0000000006000000);

/* Register bases in EE DMA channel order. These are MMIO addresses. */
enum {
    DMA_VIF0, DMA_VIF1, DMA_GIF, DMA_FROM_IPU, DMA_TO_IPU,
    DMA_SIF0, DMA_SIF1, DMA_SIF2, DMA_FROM_SPR, DMA_TO_SPR
};
DmaChannel *g_SceDmaChannelTable[10] PAL_DATA("dma_channel_regs") = {
    [DMA_VIF0] = (DmaChannel *)0x10008000, [DMA_VIF1] = (DmaChannel *)0x10009000,
    [DMA_GIF] = (DmaChannel *)0x1000A000,
    [DMA_FROM_IPU] = (DmaChannel *)0x1000B000, [DMA_TO_IPU] = (DmaChannel *)0x1000B400,
    [DMA_SIF0] = (DmaChannel *)0x1000C000, [DMA_SIF1] = (DmaChannel *)0x1000C400,
    [DMA_SIF2] = (DmaChannel *)0x1000C800,
    [DMA_FROM_SPR] = (DmaChannel *)0x1000D000, [DMA_TO_SPR] = (DmaChannel *)0x1000D400
};
int g_SceDmaChannelEnableTable[10] PAL_DATA("dma_channel_enable") = {
    [DMA_VIF0] = 1, [DMA_VIF1] = 1, [DMA_GIF] = 1, [DMA_FROM_IPU] = 1,
    [DMA_TO_IPU] = 1, [DMA_FROM_SPR] = 1, [DMA_TO_SPR] = 1
};
/* sceDmaPutEnv translates channel numbers to the three D_CTRL fields. */
u8 g_SceDmaStsTable[10] PAL_DATA("dma_sts") = { [DMA_SIF0] = 1, [DMA_FROM_SPR] = 2, [DMA_FROM_IPU] = 3 };
u8 g_SceDmaStdTable[10] PAL_DATA("dma_std") = { [DMA_VIF1] = 1, [DMA_GIF] = 2, [DMA_SIF1] = 3 };
u8 g_SceDmaMfdTable[10] PAL_DATA("dma_mfd") = { [DMA_VIF1] = 2, [DMA_GIF] = 3 };
#endif
