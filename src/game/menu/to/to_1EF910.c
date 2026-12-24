/* tu_217 0x1ef910-0x1f1eb8: low; ~TODrawKick (config/tu_map.tsv) */
/* Packet buffer of the 2D interface and its basic drawing. A caller sets and opens the buffer, the drawing functions
 * append GS packets, and closing and kicking sends them by DMA; a full buffer is sent early. On top of it are filled
 * and gradient boxes, scissor and frame settings, and the glyphs of the large message font with shadow, edge or
 * italic. Used by message windows, battle windows and menus. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_psm.h"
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

void TOOpenPktbuff(void)
{
    g_TOPktCursor = g_TOPktBuf;
    GIF_CUR()->ul128 = 0;
    GIF_CUR()->ui32[0] = DMA_TAG_END(0);
    GIF_NEXT();
    GIF_CUR()->ul128 = 0;
    GIF_NEXT();
}

void TOClosePktbuff(void)
{
    u32 *buf = g_TOPktBuf;
    int qwc = ((char *)g_TOPktCursor - (char *)buf) >> 4;

    buf[0] |= qwc - 1;
    buf[7] = (qwc - 2) | 0x50000000; /* VIF code DIRECT */
}

void TODrawKick(void)
{
    if ((((char *)g_TOPktCursor - (char *)g_TOPktBuf) >> 4) >= 3) {
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceDmaSend(g_TODmaChannel, g_TOPktBuf);
        sceGsSyncPath(0, 0);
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

void TOSetPktBuffAdrs(sptr base, s32 size, s32 kickLimit)
{
    g_TOPktBuf = (u32 *)base;
    g_TOPktBufEnd = base + size;
    g_TOPktBuffKickLimit = base + kickLimit;
}

void TOSetScreenWH(s16 w, s16 h)
{
    g_TOScreenWidth = w;
    g_TOScreenHeight = h;
}

void TOGetScreenWH(u16 *w, u16 *h)
{
    *w = g_TOScreenWidth;
    *h = g_TOScreenHeight;
}

void TOBtlInitGS(void)
{
    GIF_AD_TAG(6);
    TOGsTEXFLUSH();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsTEX0(TO_VRAM_FONT, 4, SCE_GS_PSMT8, 8, 9, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1);
    TOGsTEX1(0, 0, 1, 1, 0, 0, 0);
    TOGsCLAMP(1, 1, 0, 0, 0, 0);
    TOCtrlPkt();
}

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV, 0, 7);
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
    Quad32 *vertex;

    p->data = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
    p->reg = 0x441EE;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    vertex = TOAdpWords4(p, r, g, b, a);
    vertex = TOAdpXYZ2Offset(vertex, x0, y0);
    return TOAdpXYZ2Offset(vertex, x1, y1);
}

void TOMakePktBoxXY2RGBA(int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE, 0, 4);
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(r, g, b, a);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TODrawBoxXYWHC2(int x, int y, int w, int h, u32 leftColor, u32 rightColor)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 10);
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TODrawBoxXY2C2(int x0, int y0, int x1, int y1, u32 leftColor, u32 rightColor)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 10);
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x0, y0);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x1, y0);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x0, y1);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TODrawBoxXYWHC2FW(int x, int y, int w, int h, u32 leftColor, u32 fullColor, int maxw)
{
    int r0 = leftColor & 0xFF;
    int g0 = (leftColor >> 8) & 0xFF;
    int b0 = (leftColor >> 16) & 0xFF;
    int dr = (int)(fullColor & 0xFF) - r0;
    int dg = (int)((fullColor >> 8) & 0xFF) - g0;
    int db = (int)((fullColor >> 16) & 0xFF) - b0;
    int r = dr * w / maxw + r0;
    int g = dg * w / maxw + g0;
    int b = db * w / maxw + b0;
    u32 rightColor;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 10);
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x, y);
    rightColor = (r | 0x80000000U);
    rightColor |= (b << 16) | (g << 8);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA2(leftColor);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA2(rightColor);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TOMakePktMovieFont1612Font(TextItem *, TOGlyphInfo *);
void TOMakePktMovieFont1612Edge(TextItem *, TOGlyphInfo *);

void TOMakePktMovieFont1612(TextItem *it, TOGlyphInfo *ci)
{
    TextItem lowerItem = *it;

    lowerItem.box.y0++;
    switch (it->fontMode) {
    case 1:
        TOMakePktMovieFont1612Edge(it, ci);
        TOMakePktMovieFont1612Edge(&lowerItem, ci);
        TOMakePktMovieFont1612Font(it, ci);
        TOMakePktMovieFont1612Font(&lowerItem, ci);
        it->box.x0 += ci->width + 4;
        break;
    case 3:
        TOMakePktFontLItalicEdge(it, ci);
        TOMakePktFontLItalicEdge(&lowerItem, ci);
        TOMakePktFontLItalicFont(it, ci);
        TOMakePktFontLItalicFont(&lowerItem, ci);
        it->box.x0 += ci->width + 4;
        break;
    default:
        TOMakePktMovieFont1612Edge(it, ci);
        TOMakePktMovieFont1612Edge(&lowerItem, ci);
        TOMakePktMovieFont1612Font(it, ci);
        TOMakePktMovieFont1612Font(&lowerItem, ci);
        it->box.x0 += ci->width + 4;
        break;
    }
}

void TOMakePktMovieFont1612Font(TextItem *it, TOGlyphInfo *ci)
{
    int cbp = TO_CLUT_FONT;
    int pal;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 9), 0x00043431EEEEUL);
    pal = it->clut & 0xF;
    if (pal >= 8) {
        cbp = TO_CLUT_FONT_2;
        pal -= 8;
    }
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, pal * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], 0x60);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

typedef struct {
    s8 xy[10][2];
} GlyphEdgeOffsets;
extern GlyphEdgeOffsets g_TOMovieFontEdgeOffsets;
extern GlyphEdgeOffsets g_TOFontEdgeOffsets;
void TOGsXY2(int x, int y);
void TOGsXYFrac(int x, int xo, int y, int yo);
void TOGsXYZ2Offset(int x, int y);

void TOMakePktMovieFont1612Edge(TextItem *it, TOGlyphInfo *ci)
{
    GlyphEdgeOffsets tbl = g_TOMovieFontEdgeOffsets;
    int i;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_POINT, 0, 5), 0x1EEEEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(0x80, 0x80, 0x80, 0x28);
    GIF_AD(SCE_GIF_SET_TAG(10, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 4), 0x4343UL);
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
    switch (it->fontMode) {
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
    int cbp = TO_CLUT_FONT;
    int pal;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 7);
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->clut & 0xF;
    if (pal >= 8) {
        cbp = TO_CLUT_FONT_2;
        pal -= 8;
    }
    TOGsTEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, pal * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

void _TOMakePktFont1612Font(TextItem *it, TOGlyphInfo *ci)
{
    int cbp = TO_CLUT_FONT;
    int pal;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 7);
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->clut & 0xF;
    if (pal >= 8) {
        cbp = TO_CLUT_FONT_2;
        pal -= 8;
    }
    TOGsTEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, pal * 2 + ci->clut, 0);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZOffset(it->box.x0, it->box.y0 + ci->offsetY, 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->offsetY + ci->height);
    TOCtrlPkt();
}

void TOMakePktFont1612Shadow(TextItem *it, TOGlyphInfo *ci)
{
    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 7), 0x043431EEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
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
    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 10), 0x43431EEEEEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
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
    GlyphEdgeOffsets tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 3), 0x01EEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(SCE_GIF_SET_TAG(10, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 4), 0x4343UL);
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
    GlyphEdgeOffsets tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 3), 0x01EEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(SCE_GIF_SET_TAG(10, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 4), 0x4343UL);
    for (i = 0; i < 10; i++) {
        TOGsXY2(ci->u0, ci->v0);
        TOGsXYZ2Offset(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->offsetY + tbl.xy[i][1]);
        TOGsXY2(ci->u1, ci->v1);
        TOGsXYZ2Offset(it->box.x0 + ci->width + tbl.xy[i][0], it->box.y0 + ci->offsetY + ci->height + tbl.xy[i][1]);
    }
}

void TOMakePktFontLItalicFont(TextItem *it, TOGlyphInfo *ci)
{
    int cbp = TO_CLUT_FONT;
    int pal;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND | GS_PRIM_UV, 0, 11), 0x0434343431EEUL);
    pal = it->clut & 0xF;
    if (pal >= 8) {
        cbp = TO_CLUT_FONT_2;
        pal -= 8;
    }
    TOGsTEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1);
    TOGsTEX0(ci->tbp, 2, ci->psm, 7, 0xA, 1, 0, cbp, SCE_GS_PSMCT32, 0, pal * 2 + ci->clut, 0);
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
    GlyphEdgeOffsets tbl = g_TOFontEdgeOffsets;
    int i;

    GIF_AD(SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 3), 0x01EEUL);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, SCE_GS_PSMT8, 7, 10, 1, 0, 11964, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(ci->tbp, 2, ci->psm, 7, 10, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, ((it->clut >> 4) << 1) + ci->clut, 0), GS_REG_TEX0_1);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(SCE_GIF_SET_TAG(10, 1, 1, MENU_PRIM_QUAD, 0, 8), 0x43434343UL);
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
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = GS_REG_SCISSOR_1;
    GIF_NEXT();
}

void TODrawScissorXY2(int x0, int y0, int x1, int y1)
{
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = GS_REG_SCISSOR_1;
    GIF_NEXT();
}

void TODrawScissorXYWH(int x, int y, int w, int h)
{
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = SCE_GS_SET_SCISSOR(x, x + w, y, y + h);
    GIF_CUR()->ul64[1] = GS_REG_SCISSOR_1;
    GIF_NEXT();
}

void TOMakePktFrame(int fbp, int fbw, int psm, int fbmsk)
{
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk);
    GIF_CUR()->ul64[1] = GS_REG_FRAME_1;
    GIF_NEXT();
}

void TOMakePktXYOffset(int x, int y)
{
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = ((u64)y << 32) | x;
    GIF_CUR()->ul64[1] = GS_REG_XYOFFSET_1;
    GIF_NEXT();
}
