/* tu_224 0x2004d0-0x200c58: low; unk_2004D0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

Quad32 *TOAdpBoxXY2RGBA(GsAdPacket *p, int x0, int y0, int x1, int y1, int r, int g, int b, int a);

void TOMkpMovieMessageImage(int a, int b, int c, int d, int e)
{
    g_TOPktCursor = TOAdpMovieImage(g_TOPktCursor, a, b, c, d, e);
}

void *TOAdpMovieImage(void *list, int tex, int x, int y, int w, int h)
{
    GsAdPacket *p = list;
    void *cur;

    p[0].data = 0xF08E400000008001UL;
    p[0].reg = 0x0431431431431EEEUL;
    p[1].data = 0x8000000044UL;
    p[1].reg = 0x42;
    p[2].data = 0xF;
    p[2].reg = 0x47;
    cur = TOAdpTEX0(p + 3, tex, 8, 0, 9, 7, 1, 0, 0, 0, 0, 0, 2);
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

void TODrawMesBox(u8 *id, int x, int y, int z)
{
    TOMakePktBoxXYWHRGBA(x + 4, y + 4, g_TOMesBoxW, g_TOMesBoxH, 0, 0, 0, 0x80);
    TOMkpSheetABoxXYWHC2(x, y, g_TOMesBoxW, g_TOMesBoxH, g_TOMesBoxColor0, g_TOMesBoxColor1);
    TOMkpBaseMesFont(id, x + 15, y + 2, z);
}

void TODrawMesBoxFit(u8 *text, int x, int y, int z)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    TOMakePktBoxXYWHRGBA(x + 4, y + 4, 0x1DE - size[0], g_TOMesBoxH, 0, 0, 0, 0x80);
    TOMkpSheetABoxXYWHC2(x, y, 0x1E2 - size[0], g_TOMesBoxH, g_TOMesBoxColor0, g_TOMesBoxColor1);
    TOMkpBaseMesFont(text, x + 0xF, y + 2, z);
}

void *TOAdpScrollBar(void *pkt, int x, int y, int w, int h, int pos, int page, int total)
{
    int y2;
    double dx1;
    double dx2;
    int x2;
    int ix2;
    double dy1;
    double dy2;
    double step;

    x2 = x + w;
    y2 = y + h;
    ix2 = x2 - 1;
    dx1 = x + 1;
    dy1 = y;
    dx2 = ix2;
    dy2 = y2;
    if (page >= total) {
        return pkt;
    }
    step = (dy2 - dy1) / (double)total;
    dy1 += step * (double)pos;
    dy2 = dy1 + step * (double)page;
    if (pos == 0) {
        dy1 = y;
    }
    if (pos + page >= total) {
        dy2 = y2;
    }
    pkt = TOAdpBoxXY2RGBA(pkt, x, y, x2, y2, 0x11, 0x11, 0x11, 0x80);
    return TOAdpBoxXY2RGBA(pkt, (int)dx1, (int)dy1, (int)dx2, (int)dy2, 0xF0, 0xF0, 0xF0, 0x80);
}

void TODrawScrollBar(int x, int y, int w, int h, int pos, int page, int total)
{
    int y2;
    double dx1;
    double dx2;
    int x2;
    int ix2;
    double dy1;
    double dy2;
    double step;

    x2 = x + w;
    y2 = y + h;
    ix2 = x2 - 1;
    dx1 = x + 1;
    dy1 = y;
    dx2 = ix2;
    dy2 = y2;
    if (page >= total) {
        return;
    }
    step = (dy2 - dy1) / (double)total;
    dy1 += step * (double)pos;
    dy2 = dy1 + step * (double)page;
    if (pos == 0) {
        dy1 = y;
    }
    if (pos + page >= total) {
        dy2 = y2;
    }
    TOMakePktBoxXY2RGBA(x, y, x2, y2, 0x11, 0x11, 0x11, 0x80);
    TOMakePktBoxXY2RGBA((int)dx1, (int)dy1, (int)dx2, (int)dy2, 0xF0, 0xF0, 0xF0, 0x80);
    TOCtrlPkt();
}
