/* tu_224 0x2004d0-0x200c58: low; unk_2004D0 (config/tu_map.tsv) */
/* Three kinds of 2D drawing for menus. TOMkpMovieMessageImage stretches the texture with the message text over a
 * playing movie (called from to_20D058.c). The message box shows the messages of the save and load menu
 * (tk_23CBD0.c), in a fixed width or fitted to the text. The scroll bar shows which part of a list is visible, in the
 * main menu, the shops, the save and load menu and on the battle result screen. */
#include "common.h"
#include "ffx/gs_prim.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

Quad32 *TOAdpBoxXY2RGBA(GsAdPacket *p, int x0, int y0, int x1, int y1, int r, int g, int b, int a);

void TOMkpMovieMessageImage(int tex, int x, int y, int w, int h)
{
    g_TOPktCursor = TOAdpMovieImage(g_TOPktCursor, tex, x, y, w, h);
}

void *TOAdpMovieImage(void *list, int tex, int x, int y, int w, int h)
{
    GsAdPacket *packet = list;
    void *cur;

    packet[0].data = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 15);
    packet[0].reg = 0x0431431431431EEEUL;
    packet[1].data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    packet[1].reg = GS_REG_ALPHA_1;
    packet[2].data = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    packet[2].reg = GS_REG_TEST_1;
    cur = TOAdpTEX0(packet + 3, tex, 8, 0, 9, 7, 1, 0, 0, 0, 0, 0, 2);
    cur = TOAdpWords4(cur, 0x80, 0x80, 0x80, 0x80);
    cur = TOAdpXY2(cur, 0, 0);
    cur = TOAdpXYZ2Offset(cur, x, y);
    cur = TOAdpWords4(cur, 0x80, 0x80, 0x80, 0x80);
    cur = TOAdpXY2(cur, 0x200, 0);
    cur = TOAdpXYZ2Offset(cur, x + w, y);
    cur = TOAdpWords4(cur, 0x80, 0x80, 0x80, 0x80);
    cur = TOAdpXY2(cur, 0, 0x80);
    cur = TOAdpXYZ2Offset(cur, x, y + h);
    cur = TOAdpWords4(cur, 0x80, 0x80, 0x80, 0x80);
    cur = TOAdpXY2(cur, 0x200, 0x80);
    cur = TOAdpXYZ2Offset(cur, x + w, y + h);
    return cur;
}

void TODrawMesBox(u8 *text, int x, int y, int color)
{
    TOMakePktBoxXYWHRGBA(x + 4, y + 4, g_TOMesBoxW, g_TOMesBoxH, 0, 0, 0, 0x80);
    TOMkpSheetABoxXYWHC2(x, y, g_TOMesBoxW, g_TOMesBoxH, g_TOMesBoxColor0, g_TOMesBoxColor1);
    TOMkpBaseMesFont(text, x + 15, y + 2, color);
}

void TODrawMesBoxFit(u8 *text, int x, int y, int color)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    TOMakePktBoxXYWHRGBA(x + 4, y + 4, 0x1DE - size[0], g_TOMesBoxH, 0, 0, 0, 0x80);
    TOMkpSheetABoxXYWHC2(x, y, 0x1E2 - size[0], g_TOMesBoxH, g_TOMesBoxColor0, g_TOMesBoxColor1);
    TOMkpBaseMesFont(text, x + 0xF, y + 2, color);
}

void *TOAdpScrollBar(void *pkt, int x, int y, int w, int h, int pos, int page, int total)
{
    int bottom;
    double barLeft;
    double barRight;
    int right;
    int innerRight;
    double barTop;
    double barBottom;
    double step;

    right = x + w;
    bottom = y + h;
    innerRight = right - 1;
    barLeft = x + 1;
    barTop = y;
    barRight = innerRight;
    barBottom = bottom;
    if (page >= total) {
        return pkt;
    }
    step = (barBottom - barTop) / (double)total;
    barTop += step * (double)pos;
    barBottom = barTop + step * (double)page;
    if (pos == 0) {
        barTop = y;
    }
    if (pos + page >= total) {
        barBottom = bottom;
    }
    pkt = TOAdpBoxXY2RGBA(pkt, x, y, right, bottom, 0x11, 0x11, 0x11, 0x80);
    return TOAdpBoxXY2RGBA(pkt, (int)barLeft, (int)barTop, (int)barRight, (int)barBottom, 0xF0, 0xF0, 0xF0, 0x80);
}

void TODrawScrollBar(int x, int y, int w, int h, int pos, int page, int total)
{
    int bottom;
    double barLeft;
    double barRight;
    int right;
    int innerRight;
    double barTop;
    double barBottom;
    double step;

    right = x + w;
    bottom = y + h;
    innerRight = right - 1;
    barLeft = x + 1;
    barTop = y;
    barRight = innerRight;
    barBottom = bottom;
    if (page >= total) {
        return;
    }
    step = (barBottom - barTop) / (double)total;
    barTop += step * (double)pos;
    barBottom = barTop + step * (double)page;
    if (pos == 0) {
        barTop = y;
    }
    if (pos + page >= total) {
        barBottom = bottom;
    }
    TOMakePktBoxXY2RGBA(x, y, right, bottom, 0x11, 0x11, 0x11, 0x80);
    TOMakePktBoxXY2RGBA((int)barLeft, (int)barTop, (int)barRight, (int)barBottom, 0xF0, 0xF0, 0xF0, 0x80);
    TOCtrlPkt();
}
