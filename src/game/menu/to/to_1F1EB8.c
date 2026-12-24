/* tu_218 0x1f1eb8-0x1f3280: low; ~To (config/tu_map.tsv) */
/* More 2D drawing that appends GS packets to the packet buffer of the interface. One group draws a small-font glyph
 * with its shadow and, if needed, a mark above it; the small text functions call it for every letter. Another draws
 * gradient quads and lines for the bars of the battle info window and the rows of the battle status window. Most of
 * the rest set GS registers or are short wrappers that add icons, damage numbers and window frames. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"

int TOMkpPlainDrawRegs(void)
{
    GIF_AD_TAG(5);
    GIF_AD(0, GS_REG_TEXFLUSH);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), GS_REG_TEX1_1);
    GIF_AD(SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), GS_REG_CLAMP_1);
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
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3D80, 4, SCE_GS_PSMT8, 8, 6, 1, 0, 0x2EB8, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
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
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3D80, 4, SCE_GS_PSMT8, 8, 6, 1, 0, 0x2EBC, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(((u64)((it->clut >> 4) * 2 + ci->clut) << 56) | 0x5D785A1413D80UL, GS_REG_TEX0_1);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZ2Offset(it->box.x0 + 2, it->box.y0 + 1);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width + 2, it->box.y0 + ci->height + 1);
    TOCtrlPkt();
}

void TOAdpGlyphDraw(TextItem *it, TOGlyphInfo *ci)
{
    TextItem markItem = *it;

    if (ci->marks & 1) {
        ci->u0 = 0xC;
        ci->v0 = 8;
        ci->u1 = 0x18;
        ci->v1 = 0x10;
        ci->width = 0xC;
        ci->clut = 0;
        markItem.box.y0 -= 7;
        markItem.box.x0 += 5;
        TOAdpGlyphFill(&markItem, ci);
        TOAdpGlyphEdge(&markItem, ci);
    } else {
        ci->u0 = 0xC;
        ci->v0 = 8;
        ci->u1 = 0x18;
        ci->v1 = 0x10;
        ci->width = 0xC;
        ci->clut = 1;
        markItem.box.y0 -= 7;
        markItem.box.x0 += 5;
        TOAdpGlyphFill(&markItem, ci);
        TOAdpGlyphEdge(&markItem, ci);
    }
    it->box.x0 += 5;
}

void TOMkpSetEnvWindowSheet(void)
{
    GIF_AD_TAG(6);
    GIF_AD(0, GS_REG_TEXFLUSH);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), GS_REG_TEX1_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    TOCtrlPkt();
}

void TOMkpHandCursorResetScissor(int x, int y, int hidden)
{
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    if (hidden == 0) {
        TOMkpShapeXY(0x2D, x, y);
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
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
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
    GIF_AD_TAG(5);
    GIF_AD(0, GS_REG_TEXFLUSH);
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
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
    GIF_AD_TAG(5);
    GIF_AD(0, GS_REG_TEXFLUSH);
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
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

void ToMakeBtlEasyEdgeFontChrName(int x0, int y0, int x1, int y1, u32 color0, u32 color1)
{
    int r0 = color0 & 0xFF;
    int g0 = (color0 >> 8) & 0xFF;
    int b0 = (color0 >> 16) & 0xFF;
    int a0 = color0 >> 24;
    int r1 = color1 & 0xFF;
    int g1 = (color1 >> 8) & 0xFF;
    int b1 = (color1 >> 16) & 0xFF;
    int a1 = color1 >> 24;

    GIF_CUR()->ul64[0] = 0x6024C00000008001UL;
    GIF_CUR()->ul64[1] = 0x4141EE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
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
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 0, 0, 2, 0, 0, 1, 1), GS_REG_TEST_1);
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

void TOMkpWindowFrameSheet3E00(int x0, int y0, int x1, int y1)
{
    g_TOPktCursor = TOAdpWindowFrameSheet3E00(g_TOPktCursor, x0, y0, x1, y1);
    TOCtrlPkt();
}

void TOMkpValueFontSRight(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFontSRight(g_TOPktCursor, value, x, y, clut);
    TOCtrlPkt();
}

void TOMkpButtonIconCode(u8 *s, int x, int y)
{
    g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, s[1] - 0x34, x, y);
    TOCtrlPkt();
}

void TOMkpMenuIcon(int x, int y, int icon_arg)
{
    u8 icon = icon_arg;
    g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, x, y, icon);
    TOCtrlPkt();
}

void TOMakePktBtlIcon(int icon, int x, int y)
{
    g_TOPktCursor = TOAdpBtlIcon(g_TOPktCursor, icon, x, y);
    TOCtrlPkt();
}

void TOMakePktBtlIconA(int icon, int x, int y, u8 alpha)
{
    g_TOPktCursor = TOAdpBtlIconRGBA(g_TOPktCursor, icon, x, y, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMakePktBtlDamageNumRGBA(int digit, int x, int y, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = TOAdpBtlDamageNumRGBA(g_TOPktCursor, digit, x, y, r, g, b, a);
    TOCtrlPkt();
}

void TOMkpButtonIcon(int id, int x, int y)
{
    g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, id, x, y);
    TOCtrlPkt();
}

void TOMkpBlackBarXYW(int x, int y, int w, u8 alpha)
{
    g_TOPktCursor = TOAdpBlackBarXYW(g_TOPktCursor, x, y, w, 0x80, 0x80, 0x80, alpha);
    TOCtrlPkt();
}

void TOMkpWindowFrameSheet3F00(int x0, int y0, int x1, int y1)
{
    g_TOPktCursor = TOAdpWindowFrameSheet3F00(g_TOPktCursor, x0, y0, x1, y1);
    TOCtrlPkt();
}
