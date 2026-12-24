/* tu_218 0x1f1eb8-0x1f3280: low; ~To (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"

int TOMkpPlainDrawRegs(void)
{
    GIF_AD_TAG(5);
    GIF_AD(0, 0x3F);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x60, 0x14);
    GIF_AD(5, 8);
    TOCtrlPkt();
    NO_RESULT;
}

void TOGlyphAdvance(TextItem *it, TOGlyphInfo *ci)
{
    TOAdpGlyphFill(it, ci);
    TOAdpGlyphEdge(it, ci);
    if ((ci->marks & 1) || (ci->marks & 2)) {
        TOAdpGlyphDraw(it, ci);
    }
    it->box.x0 += ci->width + 1;
}

void TOAdpGlyphEdge(TextItem *it, TOGlyphInfo *ci)
{
    GIF_CUR()->ul64[0] = 0x90AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEEEUL;
    GIF_NEXT();
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0x3000F, 0x47);
    GIF_AD(0x2005D705A1313D80UL, 6);
    GIF_AD(((u64)ci->psm << 20) | ((u64)0x2EB8 << 37) | ((u64)((it->clut & 0xF) * 2 + ci->clut) << 56), 0x16);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZ2Offset(it->box.x0, it->box.y0);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->height);
    TOCtrlPkt();
}

void TOAdpGlyphFill(TextItem *it, TOGlyphInfo *ci)
{
    GIF_CUR()->ul64[0] = 0x90AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEEEUL;
    GIF_NEXT();
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0x3000F, 0x47);
    GIF_AD(0x4005D785A1313D80UL, 6);
    GIF_AD(((u64)((it->clut >> 4) * 2 + ci->clut) << 56) | 0x5D785A1413D80UL, 6);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZ2Offset(it->box.x0 + 2, it->box.y0 + 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width + 2, it->box.y0 + ci->height + 1);
    TOCtrlPkt();
}

void TOAdpGlyphDraw(TextItem *it, TOGlyphInfo *ci)
{
    TextItem tmp = *it;

    if (ci->marks & 1) {
        ci->u0 = 0xC;
        ci->v0 = 8;
        ci->u1 = 0x18;
        ci->v1 = 0x10;
        ci->width = 0xC;
        ci->clut = 0;
        tmp.box.y0 -= 7;
        tmp.box.x0 += 5;
        TOAdpGlyphFill(&tmp, ci);
        TOAdpGlyphEdge(&tmp, ci);
    } else {
        ci->u0 = 0xC;
        ci->v0 = 8;
        ci->u1 = 0x18;
        ci->v1 = 0x10;
        ci->width = 0xC;
        ci->clut = 1;
        tmp.box.y0 -= 7;
        tmp.box.x0 += 5;
        TOAdpGlyphFill(&tmp, ci);
        TOAdpGlyphEdge(&tmp, ci);
    }
    it->box.x0 += 5;
}

void TOMkpSetEnvWindowSheet(void)
{
    GIF_AD_TAG(6);
    GIF_AD(0, 0x3F);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0x2005D40621313E00UL, 6);
    GIF_AD(0x60, 0x14);
    GIF_AD(0, 8);
    TOCtrlPkt();
}

void TOMkpHandCursorResetScissor(int a, int b, int c)
{
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    if (c == 0) {
        TOMkpShapeXY(0x2D, a, b);
    }
    TOCtrlPkt();
}

void TOCopyFrameBuff(int sbp, int dbp, int psm)
{
    GIF_CUR()->ul64[0] = 0x4000000000008001UL;
    GIF_CUR()->ul64[1] = 0xEEEE;
    GIF_NEXT();
    GIF_AD(GS_SET_BITBLTBUF(sbp, 8, psm, dbp, 8, psm), 0x50);
    GIF_AD(0, 0x51);
    GIF_AD(0xE000000200UL, 0x52);
    GIF_AD(2, 0x53);
    TOCtrlPkt();
}

void TOSetPolyG4A_XYWH(R4Quad *q, int x, int y, int w, int h)
{
    q->x[0] = q->x[2] = x;
    q->x[1] = q->x[3] = x + w;
    q->y[0] = q->y[1] = y;
    q->y[2] = q->y[3] = y + h;
}

void TOSetPolyG4A_XY4(R4Quad *q, int x0, int y0, int x1, int y1)
{
    q->x[0] = q->x[2] = x0;
    q->x[1] = q->x[3] = x1;
    q->y[0] = q->y[1] = y0;
    q->y[2] = q->y[3] = y1;
}

void TOSetPolyG4A_RGBA(R4Quad *q, u32 i, u8 r, u8 g, u8 b, u8 a)
{
    if (i < 4) {
        q->r[i] = r;
        q->g[i] = g;
        q->b[i] = b;
        q->a[i] = a;
    } else {
        q->r[0] = q->r[1] = q->r[2] = q->r[3] = r;
        q->g[0] = q->g[1] = q->g[2] = q->g[3] = g;
        q->b[0] = q->b[1] = q->b[2] = q->b[3] = b;
        q->a[0] = q->a[1] = q->a[2] = q->a[3] = a;
    }
}

void TODrawPolyG4A(R4Quad *q)
{
    int i;

    GIF_AD(0x1000000000000003UL, 0xE);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0x3000FUL, 0x47);
    GIF_AD(0, 8);
    GIF_AD(0x2026400000008004UL, 0x41);
    for (i = 0; i < 4; i++) {
        TOGsWords4(q->r[i], q->g[i], q->b[i], q->a[i]);
        GIF_CUR()->ui32[0] = (q->x[i] + 0x700) << 4;
        GIF_CUR()->ui32[1] = (q->y[i] + 0x730) << 4;
        GIF_CUR()->ui32[2] = 0x4000;
        GIF_CUR()->ui32[3] = 0;
        GIF_NEXT();
    }
    TOCtrlPkt();
}

void TOMakePktBarCaps(int x, int y, int w)
{
    GIF_CUR()->ul64[0] = 0x1000000000008005UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(0, 0x3F);
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), 0x40);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x2005D48621313F00UL, 6);
    GIF_CUR()->ul64[0] = 0x30AF400000008006UL;
    GIF_CUR()->ul64[1] = 0x431;
    GIF_NEXT();
    w -= 0x87;
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0, 0x42);
    TOGsXYZ2Offset(x, y);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x55, 0x83);
    TOGsXYZ2Offset(x + 0x55, y + 0x41);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x55, 0x42);
    TOGsXYZ2Offset(x + 0x55, y);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x5B, 0x83);
    TOGsXYZ2Offset(x + 0x55 + w, y + 0x41);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x5B, 0x42);
    TOGsXYZ2Offset(x + 0x55 + w, y);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xB2, 0x83);
    TOGsXYZ2Offset(x + 0x55 + w + 0x57, y + 0x41);
    TOCtrlPkt();
}

void TOMakePktBarCapsRGBA(int x, int y, int w, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x1000000000008005UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(0, 0x3F);
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), 0x40);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x2005D48621313F00UL, 6);
    GIF_CUR()->ul64[0] = 0x30AF400000008006UL;
    GIF_CUR()->ul64[1] = 0x431;
    GIF_NEXT();
    if (w <= 0xB2) {
        w = 0xB2;
    }
    w -= 0xAC;
    TOGsWords4(r, g, b, a);
    TOGsXY2(0, 0);
    TOGsXYZ2Offset(x, y);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x55, 0x41);
    TOGsXYZ2Offset(x + 0x55, y + 0x41);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x55, 0);
    TOGsXYZ2Offset(x + 0x55, y);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x5B, 0x41);
    TOGsXYZ2Offset(x + 0x55 + w, y + 0x41);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x5B, 0);
    TOGsXYZ2Offset(x + 0x55 + w, y);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0xB2, 0x41);
    TOGsXYZ2Offset(x + 0x55 + w + 0x57, y + 0x41);
    TOCtrlPkt();
}

void ToMakeBtlEasyEdgeFontChrName(int x0, int y0, int x1, int y1, u32 c0, u32 c1)
{
    int r0 = c0 & 0xFF;
    int g0 = (c0 >> 8) & 0xFF;
    int b0 = (c0 >> 16) & 0xFF;
    int a0 = c0 >> 24;
    int r1 = c1 & 0xFF;
    int g1 = (c1 >> 8) & 0xFF;
    int b1 = (c1 >> 16) & 0xFF;
    int a1 = c1 >> 24;

    GIF_CUR()->ul64[0] = 0x6024C00000008001UL;
    GIF_CUR()->ul64[1] = 0x4141EE;
    GIF_NEXT();
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    TOGsWords4(r0, g0, b0, a0);
    TOGsXYZOffset(x0, y0, 1);
    TOGsWords4(r1, g1, b1, a1);
    TOGsXYZOffset(x1, y1, 1);
    TOCtrlPkt();
}

void TOMakePktZClear(int x0, int y0, int x1, int y1, int z)
{
    GIF_CUR()->ul64[0] = 0x6020C00000008001UL;
    GIF_CUR()->ul64[1] = 0x4141EE;
    GIF_NEXT();
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0x32001, 0x47);
    TOGsWords4(0, 0, 0, 0);
    TOGsXYZOffset(x0, y0, z);
    TOGsWords4(0, 0, 0, 0);
    TOGsXYZOffset(x1, y1, z);
    TOCtrlPkt();
}

void TOMkpSetEnvScreenScissor(void)
{
    g_TOPktCursor = TOAdpSetEnvScreenScissor(g_TOPktCursor);
    TOCtrlPkt();
}

void TOMkpWindowFrameSheet3E00(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpWindowFrameSheet3E00(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpValueFontSRight(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpValueFontSRight(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpButtonIconCode(u8 *s, int b, int c)
{
    g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, s[1] - 0x34, b, c);
    TOCtrlPkt();
}

void TOMkpMenuIcon(int a, int b, int cArg)
{
    u8 c = cArg;
    g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, a, b, c);
    TOCtrlPkt();
}

void TOMakePktBtlIcon(int a, int b, int c)
{
    g_TOPktCursor = TOAdpBtlIcon(g_TOPktCursor, a, b, c);
    TOCtrlPkt();
}

void TOMakePktBtlIconA(int a, int b, int c, u8 d)
{
    g_TOPktCursor = TOAdpBtlIconRGBA(g_TOPktCursor, a, b, c, 0x80, 0x80, 0x80, d);
    TOCtrlPkt();
}

void TOMakePktBtlDamageNumRGBA(int a, int b, int c, u8 d, u8 e, u8 f, u8 g)
{
    g_TOPktCursor = TOAdpBtlDamageNumRGBA(g_TOPktCursor, a, b, c, d, e, f, g);
    TOCtrlPkt();
}

void TOMkpButtonIcon(int a, int b, int c)
{
    g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, a, b, c);
    TOCtrlPkt();
}

void TOMkpBlackBarXYW(int a, int b, int c, u8 d)
{
    g_TOPktCursor = TOAdpBlackBarXYW(g_TOPktCursor, a, b, c, 0x80, 0x80, 0x80, d);
    TOCtrlPkt();
}

void TOMkpWindowFrameSheet3F00(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpWindowFrameSheet3F00(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}
