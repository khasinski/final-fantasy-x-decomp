/* tu_218 0x1f1eb8-0x1f3280: low; ~To (config/tu_map.tsv) */
/* More 2D drawing that appends GS packets to the packet buffer of the interface. One group draws a small-font glyph
 * with its shadow and, if needed, a mark above it; the small text functions call it for every letter. Another draws
 * gradient quads and lines for the bars of the battle info window and the rows of the battle status window. Most of
 * the rest set GS registers or are short wrappers that add icons, damage numbers and window frames. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_screens.h"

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

/* Only the lower two mark bits request an extra sprite above the glyph. */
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 9);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(4, TO_REGS_SPRITE);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_ASCII_FONT, 4, SCE_GS_PSMT8, 8, 6, 1, 0, TO_CLUT_FONT, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(((u64)ci->psm << 20) | ((u64)TO_CLUT_FONT << 37) | ((u64)((it->clut & 0xF) * 2 + ci->clut) << 56), GS_REG_TEX2_1);
    TOGsWords4(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    TOGsXY2(ci->u0, ci->v0);
    TOGsXYZ2Offset(it->box.x0, it->box.y0);
    TOGsXY2(ci->u1, ci->v1);
    TOGsXYZ2Offset(it->box.x0 + ci->width, it->box.y0 + ci->height);
    TOCtrlPkt();
}

void TOAdpGlyphFill(TextItem *it, TOGlyphInfo *ci)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 9);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(4, TO_REGS_SPRITE);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_ASCII_FONT, 4, SCE_GS_PSMT8, 8, 6, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_ASCII_FONT, 4, SCE_GS_PSMT4, 8, 6, 1, 0, TO_CLUT_FONT_2, SCE_GS_PSMCT32, 0, (it->clut >> 4) * 2 + ci->clut, 0), GS_REG_TEX0_1);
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
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), GS_REG_TEX1_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    TOCtrlPkt();
}

void TOMkpHandCursorResetScissor(int x, int y, int hidden)
{
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    if (hidden == 0) {
        TOMkpShapeXY(MENU_SHAPE_HAND_CURSOR, x, y);
    }
    TOCtrlPkt();
}

void TOCopyFrameBuff(int sbp, int dbp, int psm)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 4);
    GIF_CUR()->ul64[1] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD, GIF_REG_AD);
    GIF_NEXT();
    GIF_AD(GS_SET_BITBLTBUF(sbp, 8, psm, dbp, 8, psm), GS_REG_BITBLTBUF);
    GIF_AD(0, GS_REG_TRXPOS);
    GIF_AD((u64)MENU_SCREEN_W | ((u64)224 << 32), GS_REG_TRXREG);
    GIF_AD(2, GS_REG_TRXDIR); /* inside the GS */
    TOCtrlPkt();
}

void TOSetPolyG4A_XYWH(R4Quad *quad, int x, int y, int w, int h)
{
    quad->x[0] = quad->x[2] = x;
    quad->x[1] = quad->x[3] = x + w;
    quad->y[0] = quad->y[1] = y;
    quad->y[2] = quad->y[3] = y + h;
}

void TOSetPolyG4A_XY4(R4Quad *quad, int x0, int y0, int x1, int y1)
{
    quad->x[0] = quad->x[2] = x0;
    quad->x[1] = quad->x[3] = x1;
    quad->y[0] = quad->y[1] = y0;
    quad->y[2] = quad->y[3] = y1;
}

/* Indices beyond the last corner set one color for the whole quad. */
void TOSetPolyG4A_RGBA(R4Quad *quad, u32 i, u8 r, u8 g, u8 b, u8 a)
{
    if (i < 4) {
        quad->r[i] = r;
        quad->g[i] = g;
        quad->b[i] = b;
        quad->a[i] = a;
    } else {
        quad->r[0] = quad->r[1] = quad->r[2] = quad->r[3] = r;
        quad->g[0] = quad->g[1] = quad->g[2] = quad->g[3] = g;
        quad->b[0] = quad->b[1] = quad->b[2] = quad->b[3] = b;
        quad->a[0] = quad->a[1] = quad->a[2] = quad->a[3] = a;
    }
}

void TODrawPolyG4A(R4Quad *quad)
{
    int i;

    GIF_AD(SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1), GIF_REG_AD);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 2), TO_REGS_COLOR_VERTEX);
    for (i = 0; i < 4; i++) {
        TOGsWords4(quad->r[i], quad->g[i], quad->b[i], quad->a[i]);
        GIF_CUR()->ui32[0] = (quad->x[i] + MENU_ORIGIN_X) << 4;
        GIF_CUR()->ui32[1] = (quad->y[i] + MENU_ORIGIN_Y) << 4;
        GIF_CUR()->ui32[2] = 0x4000;
        GIF_CUR()->ui32[3] = 0;
        GIF_NEXT();
    }
    TOCtrlPkt();
}

/* Stretch only the middle strip. The untinted version subtracts 135
 * from the requested width, even though the two caps span 172 pixels. */
void TOMakePktBarCaps(int x, int y, int w)
{
    GIF_AD_TAG(5);
    GIF_AD(0, GS_REG_TEXFLUSH);
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 3);
    GIF_CUR()->ul64[1] = TO_REGS_TEX_VERTEX;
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
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 3);
    GIF_CUR()->ul64[1] = TO_REGS_TEX_VERTEX;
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
    int alpha0 = color0 >> 24;
    int r1 = color1 & 0xFF;
    int g1 = (color1 >> 8) & 0xFF;
    int b1 = (color1 >> 16) & 0xFF;
    int alpha1 = color1 >> 24;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_LINE | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 6);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(2, TO_REGS_COLORED_PAIR);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsWords4(r0, g0, b0, alpha0);
    TOGsXYZOffset(x0, y0, 1);
    TOGsWords4(r1, g1, b1, alpha1);
    TOGsXYZOffset(x1, y1, 1);
    TOCtrlPkt();
}

void TOMakePktZClear(int x0, int y0, int x1, int y1, int z)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_LINE | GS_PRIM_BLEND, 0, 6);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(2, TO_REGS_COLORED_PAIR);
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

void TOMkpButtonIconCode(u8 *code, int x, int y)
{
    g_TOPktCursor = TOAdpButtonIcon(g_TOPktCursor, code[1] - 0x34, x, y);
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

#ifndef FFX_MSG_LEGACY
void TOMakePktBtlDamageNumRGBA(int digit, int x, int y, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = TOAdpBtlDamageNumRGBA(g_TOPktCursor, digit, x, y, r, g, b, a);
    TOCtrlPkt();
}
#endif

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
