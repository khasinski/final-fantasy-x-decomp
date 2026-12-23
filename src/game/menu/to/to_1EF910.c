/* tu_217 0x1ef910-0x1f1eb8: low; ~TODrawKick (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ui_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void TOInitScreen(void)
{
    TOSetScreenWH(0x200, 0x1A0);
    g_TODmaChannel = sceDmaGetChan(1);
}

extern u32 *_to_pkt_buf __asm__("g_TOPktBuf");

void TOOpenPktbuff(void)
{
    g_TOPktCursor = _to_pkt_buf;
    GIF_CUR()->ul128 = 0;
    GIF_CUR()->ui32[0] = 0x70000000;
    GIF_NEXT();
    GIF_CUR()->ul128 = 0;
    GIF_NEXT();
}

void TOClosePktbuff(void)
{
    u32 *buf = _to_pkt_buf;
    int n = ((char *)g_TOPktCursor - (char *)buf) >> 4;

    buf[0] |= n - 1;
    buf[7] = (n - 2) | 0x50000000;
}

void TODrawKick(void)
{
    if ((((char *)g_TOPktCursor - (char *)_to_pkt_buf) >> 4) >= 3) {
        FlushCache(0);
        func_002DA610(0, 0);
        sceDmaSend(g_TODmaChannel, _to_pkt_buf);
        func_002DA610(0, 0);
    }
}

void TOCtrlPkt(void)
{
    if (g_TOAddPktEnabled != 0) {
        if (!(g_TOPktCursor < (void *)g_TOPktBuffKickLimit)) {
            TOClosePktbuff();
            TODrawKick();
            EE_PROTO(int (*)(void), TOOpenPktbuff)(); /* the original does not turn this into a jump */
        }
    }
}

void *TOGetPktAdrs(void)
{
    return g_TOPktCursor;
}

void *TOGetFreeBuffAdrs(void)
{
    return &g_TOFreeBuff;
}

void TOSetPktBuffAdrs(sptr base, s32 off1, s32 off2)
{
    g_TOPktBuf = base;
    g_TOPktBufEnd = base + off1;
    g_TOPktBuffKickLimit = base + off2;
}

void TOSetScreenWH(s16 a, s16 b)
{
    g_TOScreenWidth = a;
    g_TOScreenHeight = b;
}

void TOGetScreenWH(u16 *a, u16 *b)
{
    *a = g_TOScreenWidth;
    *b = g_TOScreenHeight;
}

void TOBtlInitGS(void)
{
    GIF_AD_TAG(6);
    TOGsTEXFLUSH();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsTEX0(0x3C00, 4, 0x13, 8, 9, 1, 0, 0x2EB8, 0, 0, 0, 1);
    TOGsTEX1(0, 0, 1, 1, 0, 0, 0);
    TOGsCLAMP(1, 1, 0, 0, 0, 0);
    TOCtrlPkt();
}

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x70A6400000008001UL;
    GIF_CUR()->ul64[1] = 0x441441E;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsWords4(0x10, 0x10, 0x70, 0x58);
    TOGsXYZ2Offset(x0, y0);
    TOGsXYZ2Offset(x1, y0);
    TOGsWords4(0x50, 0x50, 0x50, 0x60);
    TOGsXYZ2Offset(x0, y1);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

Quad32 *TOAdpBoxXY2RGBA(GsAdPacket *p, int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    Quad32 *q;

    p->data = 0x50A3400000008001UL;
    p->reg = 0x441EE;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    q = TOAdpWords4(p, r, g, b, a);
    q = TOAdpXYZ2Offset(q, x0, y0);
    return TOAdpXYZ2Offset(q, x1, y1);
}

void TOMakePktBoxXY2RGBA(int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x0, y0);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TOMakePktDirectBoxXYWH(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x4003400000008001UL;
    GIF_CUR()->ul64[1] = 0x441E;
    GIF_NEXT();
    TOGsTEST(1, 1, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TODrawBoxXY2RGBA(int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x0, y0);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TODrawBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TODrawBoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1)
{
    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA2(c1);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA2(c1);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TODrawBoxXY2C2(int x0, int y0, int x1, int y1, u32 c0, u32 c1)
{
    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x0, y0);
    TOGsDirectRGBA2(c1);
    TOGsXYZ2Offset(x1, y0);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x0, y1);
    TOGsDirectRGBA2(c1);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TODrawBoxXYWHC2FW(int x, int y, int w, int h, u32 c0, u32 c1, int maxw)
{
    int r0 = c0 & 0xFF;
    int g0 = (c0 >> 8) & 0xFF;
    int b0 = (c0 >> 16) & 0xFF;
    int r1 = (int)(c1 & 0xFF) - r0;
    int g1 = (int)((c1 >> 8) & 0xFF) - g0;
    int b1 = (int)((c1 >> 16) & 0xFF) - b0;
    int r = r1 * w / maxw + r0;
    int g = g1 * w / maxw + g0;
    int b = b1 * w / maxw + b0;
    u32 cm;

    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x, y);
    cm = (r | 0x80000000U);
    cm |= (b << 16) | (g << 8);
    TOGsDirectRGBA2(cm);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA2(c0);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA2(cm);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TOMakePktMovieFont1612Font(TextItem *, TOGlyphInfo *);
void TOMakePktMovieFont1612Edge(TextItem *, TOGlyphInfo *);

void TOMakePktMovieFont1612(TextItem *it, TOGlyphInfo *ci)
{
    TextItem tmp = *it;

    tmp.box.y0++;
    switch (it->f12) {
    case 1:
        TOMakePktMovieFont1612Edge(it, ci);
        TOMakePktMovieFont1612Edge(&tmp, ci);
        TOMakePktMovieFont1612Font(it, ci);
        TOMakePktMovieFont1612Font(&tmp, ci);
        it->box.x0 += ci->width + 4;
        break;
    case 3:
        TOMakePktFontLItalicEdge(it, ci);
        TOMakePktFontLItalicEdge(&tmp, ci);
        TOMakePktFontLItalicFont(it, ci);
        TOMakePktFontLItalicFont(&tmp, ci);
        it->box.x0 += ci->width + 4;
        break;
    default:
        TOMakePktMovieFont1612Edge(it, ci);
        TOMakePktMovieFont1612Edge(&tmp, ci);
        TOMakePktMovieFont1612Font(it, ci);
        TOMakePktMovieFont1612Font(&tmp, ci);
        it->box.x0 += ci->width + 4;
        break;
    }
}

void TOMakePktMovieFont1612Font(TextItem *it, TOGlyphInfo *ci)
{
    int col = 0x2EB8;
    int row;

    GIF_AD(0x90AB400000008001UL, 0x00043431EEEEUL);
    row = it->f13 & 0xF;
    if (row >= 8) {
        col = 0x2EBC;
        row -= 8;
    }
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEX0(ci->tbp, 2, 0x13, 7, 0xA, 1, 0, col, 0, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, col, 0, 0, row * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], 0x60);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

typedef struct {
    s8 xy[10][2];
} To56FE90;
extern To56FE90 g_TOMovieFontEdgeOffsets;
extern To56FE90 g_TOFontEdgeOffsets;
void TOGsXY2(int a, int b);
void TOGsXYFrac(int a, int b, int c, int d);
void TOGsXYZ2Offset(int a, int b);

void TOMakePktMovieFont1612Edge(TextItem *it, TOGlyphInfo *ci)
{
    To56FE90 tbl = g_TOMovieFontEdgeOffsets;
    int i;

    GIF_AD(0x5000400000008001UL, 0x1EEEEUL);
    GIF_AD(0x2005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(0x80, 0x80, 0x80, 0x28);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        TOGsXY2(ci->u0, ci->v0);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXY2(ci->u1, ci->v1);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
    }
    TOCtrlPkt();
}

void TOMakePktFont1612(TextItem *it, TOGlyphInfo *ci)
{
    switch (it->f12) {
    case 1:
        TOMakePktFont1612Edge(it, ci);
        TOMakePktFont1612Font(it, ci);
        it->box.x0 += ci->width + 4;
        break;
    case 3:
        TOMakePktFontLItalicEdge(it, ci);
        TOMakePktFontLItalicFont(it, ci);
        it->box.x0 += ci->width + 4;
        break;
    case 0:
    default:
        TOMakePktFont1612Shadow(it, ci);
        TOMakePktFont1612Font(it, ci);
        it->box.x0 += ci->width + 2;
        break;
    }
}

void TOMakePktFont1612Font(TextItem *it, TOGlyphInfo *ci)
{
    int cbp = 0x2EB8;
    int pal;

    GIF_CUR()->ul64[0] = 0x70AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->f13 & 0xF;
    if (pal >= 8) {
        cbp = 0x2EBC;
        pal -= 8;
    }
    TOGsTEX0(ci->tbp, 2, 0x13, 7, 0xA, 1, 0, cbp, 0, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, 0, 0, pal * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

void _TOMakePktFont1612Font(TextItem *it, TOGlyphInfo *ci)
{
    int cbp = 0x2EB8;
    int pal;

    GIF_CUR()->ul64[0] = 0x70AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->f13 & 0xF;
    if (pal >= 8) {
        cbp = 0x2EBC;
        pal -= 8;
    }
    TOGsTEX0(ci->tbp, 2, 0x13, 7, 0xA, 1, 0, cbp, 0, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, 0, 0, pal * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

void TOMakePktFont1612Shadow(TextItem *it, TOGlyphInfo *ci)
{
    GIF_AD(0x70AB400000008001UL, 0x043431EEUL);
    GIF_AD(0x4005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EBC, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_CUR()->ui32[0] = (ci->u0 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->v0 << 4) + 8;
    GIF_NEXT();
    TOGsXYZOffset(it->box.x0 + 2, it->box.y0 + ci->offsetY + 2, 1);
    GIF_CUR()->ui32[0] = (ci->u1 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->v1 << 4) + 8;
    GIF_NEXT();
    TOGsXYZ2Offset(it->box.x0 + ci->width + 2, it->box.y0 + ci->offsetY + ci->height + 2);
    TOCtrlPkt();
}

void _TOMakePktFont1612Shadow(TextItem *it, TOGlyphInfo *ci)
{
    GIF_AD(0xA0AF400000008001UL, 0x43431EEEEEUL);
    GIF_AD(0x4005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EBC, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 1);
    TOGsTEX1(0, 0, 1, 0, 0, 0, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_CUR()->ui32[0] = (ci->u0 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->v0 << 4) + 8;
    GIF_NEXT();
    TOGsXYZOffset(it->box.x0 + 2, it->box.y0 + ci->offsetY + 2, 1);
    GIF_CUR()->ui32[0] = (ci->u1 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->v1 << 4) + 8;
    GIF_NEXT();
    TOGsXYZ2Offset(it->box.x0 + ci->width + 2, it->box.y0 + ci->offsetY + ci->height + 2);
}

void TOMakePktFont1612Edge(TextItem *it, TOGlyphInfo *ci)
{
    To56FE90 tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        TOGsXY2(ci->u0, ci->v0);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXY2(ci->u1, ci->v1);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
    }
    TOCtrlPkt();
}

void _TOMakePktFont1612Edge(TextItem *it, TOGlyphInfo *ci)
{
    To56FE90 tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        TOGsXY2(ci->u0, ci->v0);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXY2(ci->u1, ci->v1);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
    }
}

void TOMakePktFontLItalicFont(TextItem *it, TOGlyphInfo *ci)
{
    int col = 0x2EB8;
    int row;

    GIF_AD(0xB0AA400000008001UL, 0x0434343431EEUL);
    row = it->f13 & 0xF;
    if (row >= 8) {
        col = 0x2EBC;
        row -= 8;
    }
    TOGsTEX0(ci->tbp, 2, 0x13, 7, 0xA, 1, 0, col, 0, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, col, 0, 0, row * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXYFrac(ci->u0, 8, ci->v0, 8);
    TOGsXYZOffset(it->box.x0 + 5, it->box.y0 + ci->offsetY, 1);
    TOGsXYFrac(ci->u1, -4, ci->v0, 8);
    TOGsXYZOffset(it->box.x0 + ci->width + 5, it->box.y0 + ci->offsetY, 1);
    TOGsXYFrac(ci->u0, 8, ci->v1, 8);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY + ci->height, 1);
    TOGsXYFrac(ci->u1, -4, ci->v1, 8);
    TOGsXYZOffset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height, 1);
    TOCtrlPkt();
}

void TOMakePktFontLItalicEdge(TextItem *it, TOGlyphInfo *ci)
{
    To56FE90 tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->tbp, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->clut, 0), 6);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x80AE40000000800AUL, 0x43434343UL);
    for (i = 0; i < 10; i++) {
        TOGsXYFrac(ci->u0, 8, ci->v0, 8);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0] + 5, it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXYFrac(ci->u1, -4, ci->v0, 8);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0] + 5, it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXYFrac(ci->u0, 8, ci->v1, 8);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
        TOGsXYFrac(ci->u1, -4, ci->v1, 8);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
    }
    TOCtrlPkt();
}

void TOMakePktScissor(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void TODrawScissorXY2(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void TODrawScissorXYWH(int x, int y, int w, int h)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x, x + w, y, y + h);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void TOMakePktFrame(int fbp, int fbw, int psm, int fbmsk)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_FRAME(fbp, fbw, psm, fbmsk);
    GIF_CUR()->ul64[1] = 0x4C;
    GIF_NEXT();
}

void TOMakePktXYOffset(int x, int y)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = ((u64)y << 32) | x;
    GIF_CUR()->ul64[1] = 0x18;
    GIF_NEXT();
}
